#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include "NativeRecoverySession.hpp"
#include "NativeRecoveryClient.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/MissedMessageRequestMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/MissedMessageRequestAckMessage.hpp"
#include "external/nativetradinggatewayrecovery-ntgi/v21.3/messages/session/MissedMessageReportMessage.hpp"

namespace sim::replay::ntgirecovery {

namespace protocol = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The NtgiRecovery service: what the order entry's gateway told each user, kept by partition and sequence number,
// and served to that user again, logged on here while it is logged on at the order entry.
template <typename Send>
class Server {
public:
    // A login the service accepts; with none registered, any login is accepted - of a user logged on at the order entry.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A new client connection, writing through `send`; returns the session's own number, handed out once and never again.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        clients_.emplace(client, std::make_unique<Client>(*this, std::move(send)));
        return client;
    }

    void disconnect(std::size_t client) { clients_.erase(client); }

    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        if (const auto held = clients_.find(client); held != clients_.end()) held->second->session.on_bytes(data, length);
    }

    // What the order entry's gateway tells: 'L' a user logged on, 'O' a session that had logged on ended, 'R' a message
    // told to a user, kept under its partition and sequence number.
    void on_notice(char kind, std::string_view user, std::uint64_t partition, std::uint64_t sequence, const char* bytes, std::size_t length) {
        switch (kind) {
            case 'L': ++online_[std::string(user)]; break;
            case 'O': if (const auto found = online_.find(std::string(user)); found != online_.end() && --found->second == 0) online_.erase(found); break;
            case 'R': kept_[{ std::string(user), partition }].push_back({ sequence, std::string(bytes, length) }); ++count_; break;
            default: break;
        }
    }

    // A notice framed for a link: its kind, the user's length and the user, its partition and sequence, then the message.
    static std::string notice(char kind, std::string_view user, std::uint64_t partition, std::uint64_t sequence, const char* bytes, std::size_t length) {
        std::string framed(1 + 1 + user.size() + 16 + length, '\0');
        framed[0] = kind;
        framed[1] = static_cast<char>(user.size());
        std::memcpy(framed.data() + 2, user.data(), user.size());
        std::memcpy(framed.data() + 2 + user.size(), &partition, 8);
        std::memcpy(framed.data() + 10 + user.size(), &sequence, 8);
        if (length > 0) std::memcpy(framed.data() + 18 + user.size(), bytes, length);
        return framed;
    }

    // A notice as a link carried it.
    void on_message(const char* data, std::size_t size) {
        if (size < 2 || size < 18 + static_cast<std::size_t>(static_cast<unsigned char>(data[1]))) return;
        const std::size_t named = static_cast<unsigned char>(data[1]);
        std::uint64_t partition = 0, sequence = 0;
        std::memcpy(&partition, data + 2 + named, 8);
        std::memcpy(&sequence, data + 10 + named, 8);
        on_notice(data[0], std::string_view(data + 2, named), partition, sequence, data + 18 + named, size - 18 - named);
    }

    // How many messages it keeps, of every user.
    std::size_t kept() const { return count_; }

    // The time: every session fires what is due by it. The loop calls it.
    void tick() { for (auto& held : clients_) held.second->session.tick(); }

    // Has a client's session ended - logged out, gone silent, or done (the chart's wait after a report)? Its connection
    // is then the loop's to close.
    bool ended(std::size_t client) const {
        const auto held = clients_.find(client);
        return held == clients_.end() || held->second->lost;
    }

private:
    struct Client {
        Server& server;
        Send send;
        std::string user{};   // the user it logged on as: what it is served is that user's
        nativerecovery::Session<Send, Client> session;
        bool lost = false;

        Client(Server& owner, Send writer) : server(owner), send(std::move(writer)), session(send, *this) {}

        std::optional<nativerecovery::status> login(auto username, auto password) {
            const auto refused = server.login(username, password);
            if (!refused) user = Server::named(username);
            return refused;
        }
        void message(std::string_view packet) { server.request(*this, packet); }
        void logout() { lost = true; }
        void finished() { lost = true; }
        void silent() { lost = true; }
    };

    static std::string named(auto value) {
        if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
        else return std::string(value);
    }

    // A logon: refused with 1 for credentials not admitted, and with 100 for a user the order entry holds no
    // session of - a recovery logon is made after the user's logon at the order entry, never before it.
    std::optional<nativerecovery::status> login(auto username, auto password) const {
        const auto user = named(username);
        if (!credentials_.empty()) {
            const auto found = credentials_.find(user);
            if (found == credentials_.end() || found->second != named(password)) return static_cast<nativerecovery::status>(1);
        }
        if (!online_.contains(user)) return static_cast<nativerecovery::status>(100);
        return std::nullopt;
    }

    // A request: answered with missed_message_request_ack_message, then what the user was told of the partition it names from and
    // including the sequence number it names, then missed_message_report_message. Known by its header, which a request's fixed
    // length and type make the same on every one.
    void request(Client& client, std::string_view packet) {
        static const protocol::missed_message_request_message probe{};
        if (packet.size() < sizeof probe || std::memcmp(packet.data(), &probe.header, sizeof probe.header) != 0) return;
        const auto& m = *protocol::missed_message_request_message::parse(reinterpret_cast<const std::byte*>(packet.data()));
        const auto partition = static_cast<std::uint64_t>(m.fields.app_id.get().value());
        const auto from = static_cast<std::int64_t>(m.fields.last_msg_seq_num.get().value());
        auto answer = [&](auto outcome) { protocol::missed_message_request_ack_message ack{}; ack.fields.missed_message_request_ack_response_type.set(static_cast<value_of<decltype(ack.fields.missed_message_request_ack_response_type)>>(outcome)); client.session.message(reinterpret_cast<const char*>(&ack), sizeof ack); };
        if (requests_[client.user]++ >= 50) { answer(1); return; }   // a user's requests for the day are spent
        if (partition != 1) { answer(2); return; }   // a partition the venue's engine is not
        answer(0);
        std::uint64_t served = 0;
        bool limited = false;
        if (const auto held = kept_.find({ client.user, partition }); held != kept_.end()) {
            for (const auto& [sequence, bytes] : held->second) {
                if (static_cast<std::int64_t>(sequence) < from) continue;
                if (served == 10000) { limited = true; break; }   // the most one request is served
                client.session.message(bytes.data(), bytes.size());
                ++served;
            }
        }
        protocol::missed_message_report_message report{};
        report.fields.missed_message_report_response_type.set(static_cast<value_of<decltype(report.fields.missed_message_report_response_type)>>(limited ? 1 : 0));
        client.session.message(reinterpret_cast<const char*>(&report), sizeof report);
    }

    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
    std::map<std::string, int, std::less<>> online_;   // each user's sessions at the order entry
    std::map<std::string, std::uint64_t, std::less<>> requests_;   // each user's requests, the day's
    std::map<std::pair<std::string, std::uint64_t>, std::vector<std::pair<std::uint64_t, std::string>>> kept_;   // by user and partition, in the order told
    std::size_t count_ = 0;
};

// What a client asking the service once is told: its logon's refusal, or the request's answer, how many messages
// it was served and the report that ended them.
struct Asked {
    long long refused = -1, ack = -1, report = -1;
    std::uint64_t served = 0;
    bool in = false;
    void accepted(nativerecovery::status) { in = true; }
    void rejected(nativerecovery::status reason) { refused = static_cast<long long>(reason); }
    void message(std::string_view packet) {
        static const protocol::missed_message_request_ack_message ack_probe{};
        static const protocol::missed_message_report_message report_probe{};
        if (packet.size() >= sizeof ack_probe && std::memcmp(packet.data(), &ack_probe.header, sizeof ack_probe.header) == 0) ack = static_cast<long long>(protocol::missed_message_request_ack_message::parse(reinterpret_cast<const std::byte*>(packet.data()))->fields.missed_message_request_ack_response_type.get().value());
        else if (packet.size() >= sizeof report_probe && std::memcmp(packet.data(), &report_probe.header, sizeof report_probe.header) == 0) report = static_cast<long long>(protocol::missed_message_report_message::parse(reinterpret_cast<const std::byte*>(packet.data()))->fields.missed_message_report_response_type.get().value());
        else ++served;
    }
    void ended() {}
};

// Logs on to `server` as `username`, and once in asks for `partition` from and including `from`; then goes.
template <typename Service>
Asked ask(Service& server, std::string_view username, std::string_view password, std::uint64_t partition, std::uint64_t from) {
    Asked asked;
    std::size_t session = 0;
    auto to_service = [&](const char* b, std::size_t n) { server.on_bytes(session, b, n); };
    nativerecovery::Client<decltype(to_service), Asked> reader(to_service, asked);
    session = server.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
    reader.login(username, password);
    if (asked.in) {
        protocol::missed_message_request_message request{};
        request.fields.app_id.set(static_cast<value_of<decltype(request.fields.app_id)>>(partition));
        request.fields.last_msg_seq_num.set(static_cast<value_of<decltype(request.fields.last_msg_seq_num)>>(from));
        reader.unsequenced(reinterpret_cast<const char*>(&request), sizeof request);
    }
    server.disconnect(session);
    return asked;
}

}  // namespace sim::replay::ntgirecovery
