#pragma once

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>

#include <cstddef>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>

namespace net {

// Non-blocking Tls server: accepts connections, completes each one's handshake as its bytes arrive, and hands
// handler(int fd, std::string_view chunk) whatever a connection's peer sent once it is open. opened(fd) is told
// when a connection's handshake completes, gone(fd) when an open connection ends.
class TlsServer {
public:
    // Listens on host:port, presenting the certificate and key in the files named - or, where either is empty, a
    // certificate it makes for itself now, which no client can verify and none meant for the simulator tries to.
    TlsServer(const std::string& host, std::uint16_t port, const std::string& certificate = {}, const std::string& key = {}) {
        context_ = ::SSL_CTX_new(::TLS_server_method());
        if (context_ == nullptr) throw std::runtime_error("tls: OpenSSL made no context");
        ::SSL_CTX_set_min_proto_version(context_, TLS1_2_VERSION);
        if (!certificate.empty() && !key.empty()) {
            if (::SSL_CTX_use_certificate_chain_file(context_, certificate.c_str()) != 1
                || ::SSL_CTX_use_PrivateKey_file(context_, key.c_str(), SSL_FILETYPE_PEM) != 1
                || ::SSL_CTX_check_private_key(context_) != 1)
                throw std::runtime_error("tls: the certificate " + certificate + " and key " + key + " cannot be used together");
        } else {
            certify();
        }

        fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
        int one = 1;
        ::setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port   = htons(port);
        ::inet_pton(AF_INET, host.c_str(), &addr.sin_addr);
        if (::bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof addr) < 0) { ::close(fd_); fd_ = -1; return; }
        ::listen(fd_, 16);
        set_nonblocking(fd_);
    }

    ~TlsServer() {
        for (auto& [fd, client] : clients_) { ::SSL_free(client.ssl); ::close(fd); }
        if (fd_ >= 0) ::close(fd_);
        ::SSL_CTX_free(context_);
    }

    TlsServer(const TlsServer&)            = delete;
    TlsServer& operator=(const TlsServer&) = delete;

    bool listening() const { return fd_ >= 0; }

    // Accepts, shakes hands, reads and writes as far as each socket lets it; true where anything moved.
    template <typename Handler, typename Gone, typename Opened>
    bool poll(Handler handler, Gone gone, Opened opened) {
        bool worked = false;
        if (fd_ >= 0) {
            for (int client; (client = ::accept(fd_, nullptr, nullptr)) >= 0; ) {
                set_nonblocking(client);
                SSL* ssl = ::SSL_new(context_);
                ::SSL_set_fd(ssl, client);
                ::SSL_set_accept_state(ssl);
                ::SSL_set_mode(ssl, SSL_MODE_ENABLE_PARTIAL_WRITE | SSL_MODE_ACCEPT_MOVING_WRITE_BUFFER);
                clients_.emplace(client, Client{ ssl });
                worked = true;
            }
        }

        for (auto at = clients_.begin(); at != clients_.end(); ) {
            const int fd = at->first;
            Client& client = at->second;

            if (!client.open) {
                const int shaken = ::SSL_do_handshake(client.ssl);
                if (shaken != 1) {
                    if (waiting(client.ssl, shaken)) { ++at; continue; }
                    // A handshake that failed never opened: nothing was told of it, so nothing is told it went.
                    ::ERR_clear_error();
                    ::SSL_free(client.ssl);
                    ::close(fd);
                    at = clients_.erase(at);
                    worked = true;
                    continue;
                }
                client.open = true;
                opened(fd);
                worked = true;
            }

            bool lost = false;
            char buffer[65536];
            for (;;) {
                const int read = ::SSL_read(client.ssl, buffer, static_cast<int>(sizeof buffer));
                if (read > 0) {
                    handler(fd, std::string_view(buffer, static_cast<std::size_t>(read)));
                    worked = true;
                    if (clients_.find(fd) == clients_.end()) break;   // the handler closed it: its Tls is gone
                    continue;
                }
                if (!waiting(client.ssl, read)) lost = true;
                break;
            }
            // The handler may have closed it.
            at = clients_.find(fd);
            if (at == clients_.end()) { at = clients_.lower_bound(fd); continue; }

            if (!lost && !write(at->second)) lost = true;
            if (lost) {
                ::ERR_clear_error();
                ::SSL_free(at->second.ssl);
                ::close(fd);
                at = clients_.erase(at);
                gone(fd);
                worked = true;
                continue;
            }
            ++at;
        }
        return worked;
    }

    // Writes to one client, keeping what its socket does not take yet for the next poll.
    void send(int client, const char* data, std::size_t len) {
        const auto found = clients_.find(client);
        if (found == clients_.end()) return;
        found->second.pending.append(data, len);
        (void)write(found->second);
    }

    // Nothing kept for a client: everything it was sent is with its socket.
    bool drained(int client) const {
        const auto found = clients_.find(client);
        return found == clients_.end() || found->second.pending.empty();
    }

    // Ends one client's connection, offering what is kept for it once and saying goodbye in Tls.
    void close(int client) {
        const auto found = clients_.find(client);
        if (found == clients_.end()) return;
        (void)write(found->second);
        ::SSL_shutdown(found->second.ssl);
        ::ERR_clear_error();
        ::SSL_free(found->second.ssl);
        ::close(client);
        clients_.erase(found);
    }

private:
    struct Client {
        SSL*        ssl = nullptr;
        bool        open = false;
        std::string pending;   // written, and not yet taken by the socket
    };

    // Is an OpenSSL call that did not finish only waiting for the socket, rather than failed?
    static bool waiting(SSL* ssl, int result) {
        const int error = ::SSL_get_error(ssl, result);
        return error == SSL_ERROR_WANT_READ || error == SSL_ERROR_WANT_WRITE;
    }

    // Hands a client's kept bytes to Tls as far as its socket takes them; false where the connection failed.
    static bool write(Client& client) {
        if (!client.open) return true;
        while (!client.pending.empty()) {
            const int wrote = ::SSL_write(client.ssl, client.pending.data(), static_cast<int>(client.pending.size()));
            if (wrote > 0) { client.pending.erase(0, static_cast<std::size_t>(wrote)); continue; }
            return waiting(client.ssl, wrote);
        }
        return true;
    }

    // A certificate of its own: a P-256 key, and a certificate for it signed with itself, good for a year from now.
    void certify() {
        EVP_PKEY* key = ::EVP_EC_gen("P-256");
        X509* certificate = ::X509_new();
        if (key == nullptr || certificate == nullptr) throw std::runtime_error("tls: OpenSSL made no key or certificate");
        ::X509_set_version(certificate, 2);
        ::ASN1_INTEGER_set(::X509_get_serialNumber(certificate), 1);
        ::X509_gmtime_adj(::X509_getm_notBefore(certificate), 0);
        ::X509_gmtime_adj(::X509_getm_notAfter(certificate), 60L * 60 * 24 * 365);
        ::X509_set_pubkey(certificate, key);
        X509_NAME* name = ::X509_get_subject_name(certificate);
        ::X509_NAME_add_entry_by_txt(name, "CN", MBSTRING_ASC, reinterpret_cast<const unsigned char*>("simulator"), -1, -1, 0);
        ::X509_set_issuer_name(certificate, name);
        const bool made = ::X509_sign(certificate, key, ::EVP_sha256()) > 0
            && ::SSL_CTX_use_certificate(context_, certificate) == 1
            && ::SSL_CTX_use_PrivateKey(context_, key) == 1;
        ::X509_free(certificate);
        ::EVP_PKEY_free(key);
        if (!made) throw std::runtime_error("tls: OpenSSL would not sign or take the certificate it made");
    }

    static void set_nonblocking(int fd) { ::fcntl(fd, F_SETFL, ::fcntl(fd, F_GETFL, 0) | O_NONBLOCK); }

    SSL_CTX*                context_ = nullptr;
    int                     fd_ = -1;
    std::map<int, Client>   clients_;
};

}  // namespace net
