#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <string_view>

#include <openssl/crypto.h>
#include <openssl/evp.h>

namespace sim::envelope {

// The Md5 (RFC 1321) of a message: the sixteen bytes in front of it while it travels in the clear.
inline void digest(const char* data, std::size_t length, char* check) {
    unsigned char computed[EVP_MAX_MD_SIZE] = {};
    unsigned int written = 0;
    EVP_Digest(data, length, computed, &written, EVP_md5(), nullptr);
    std::memcpy(check, computed, 16);
}

// Does a message carry its own Md5? Compared in constant time, as a check is.
inline bool digested(const char* data, std::size_t length, const char* check) {
    char computed[16];
    digest(data, length, computed);
    return CRYPTO_memcmp(computed, check, sizeof computed) == 0;
}

// Aes 256 in Gcm mode, each message on its own: keyed once, and given the counter each message is
// sealed or opened under. Its vector is the fixed part a connection is handed followed by the
// counter, eight bytes low byte first; what every message authenticates without encrypting goes
// in ahead of it, and its tag is the check in front of the message.
class cipher {
public:
    bool key(std::string_view key, std::string_view vector, std::string_view additional) {
        if (key.size() != 32 || vector.size() + sizeof(std::int64_t) > sizeof(iv_)) return false;
        if (!context_) context_.reset(EVP_CIPHER_CTX_new());
        key_.assign(key);
        vector_.assign(vector);
        additional_.assign(additional);
        return context_ != nullptr;
    }

    bool seal(std::int64_t counter, const char* plain, std::size_t length, char* sealed, char* tag, std::size_t tag_length) {
        auto* context = context_.get();
        int written = 0;
        const auto iv_length = vector(counter);
        auto* out = reinterpret_cast<unsigned char*>(sealed);
        return context != nullptr
            && EVP_EncryptInit_ex(context, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) == 1
            && EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(iv_length), nullptr) == 1
            && EVP_EncryptInit_ex(context, nullptr, nullptr, bytes(key_), iv_) == 1
            && EVP_EncryptUpdate(context, nullptr, &written, bytes(additional_), static_cast<int>(additional_.size())) == 1
            && EVP_EncryptUpdate(context, out, &written, reinterpret_cast<const unsigned char*>(plain), static_cast<int>(length)) == 1
            && EVP_EncryptFinal_ex(context, out + written, &written) == 1
            && EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_GET_TAG, static_cast<int>(tag_length), tag) == 1;
    }

    // Opened only where the tag in front of it is the one the key gives it.
    bool open(std::int64_t counter, const char* sealed, std::size_t length, const char* tag, std::size_t tag_length, char* plain) {
        auto* context = context_.get();
        int written = 0;
        const auto iv_length = vector(counter);
        auto* out = reinterpret_cast<unsigned char*>(plain);
        std::memcpy(tag_, tag, tag_length < sizeof(tag_) ? tag_length : sizeof(tag_));
        return context != nullptr && tag_length <= sizeof(tag_)
            && EVP_DecryptInit_ex(context, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) == 1
            && EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(iv_length), nullptr) == 1
            && EVP_DecryptInit_ex(context, nullptr, nullptr, bytes(key_), iv_) == 1
            && EVP_DecryptUpdate(context, nullptr, &written, bytes(additional_), static_cast<int>(additional_.size())) == 1
            && EVP_DecryptUpdate(context, out, &written, reinterpret_cast<const unsigned char*>(sealed), static_cast<int>(length)) == 1
            && EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_SET_TAG, static_cast<int>(tag_length), tag_) == 1
            && EVP_DecryptFinal_ex(context, out + written, &written) > 0;
    }

private:
    // The fixed part, then the counter as an eight byte integer, low byte first: the protocol's own
    // sample code hands the cipher a struct of the two, in an x86 member's memory.
    std::size_t vector(std::int64_t counter) {
        std::memcpy(iv_, vector_.data(), vector_.size());
        const auto count = static_cast<std::uint64_t>(counter);
        for (std::size_t at = 0; at < sizeof(std::int64_t); ++at)
            iv_[vector_.size() + at] = static_cast<unsigned char>(count >> (8 * at));
        return vector_.size() + sizeof(std::int64_t);
    }

    static const unsigned char* bytes(const std::string& text) { return reinterpret_cast<const unsigned char*>(text.data()); }

    struct freed { void operator()(EVP_CIPHER_CTX* context) const { EVP_CIPHER_CTX_free(context); } };

    std::unique_ptr<EVP_CIPHER_CTX, freed> context_;
    std::string key_;
    std::string vector_;
    std::string additional_;
    unsigned char iv_[32] = {};
    unsigned char tag_[16] = {};
};

}
