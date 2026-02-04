//
// Created by lucas on 1/28/26.
//

#ifndef HASHCOLLISION_ACTIVITY_MD5COLLIDER_HPP
#define HASHCOLLISION_ACTIVITY_MD5COLLIDER_HPP

#include <thread>
#include <random>
#include <string>
#include <openssl/md5.h>


class md5bruteforce {
public:
    using hash_t = std::array<char, MD5_DIGEST_LENGTH>;

private:
    hash_t m_target_hash;
    std::string m_guess;

    void fill_string_sequential(std::string& str) {
        str = m_guess;

        if (m_guess[0] >= ' ' && m_guess[0] < '~') {
            ++m_guess[0];
        }

        for (std::size_t i{0}; i < m_guess.size(); ++i) {
            if (m_guess[i] == '~') {
                m_guess[i] = ' ';

                if (i + 1 < m_guess.size()) {
                    ++m_guess[i + 1];
                } else if (i == m_guess.size() - 1) {
                    m_guess.append(" ");
                }
            }
        }
    }

public:
    explicit md5bruteforce(const hash_t& target_hash) :
        m_target_hash{target_hash},
        m_guess{" "} {}

    [[nodiscard]] const hash_t& target_hash() const {
        return m_target_hash;
    }

    [[nodiscard]] std::string get_collison_string() {
        std::string guess{" "};
        hash_t guess_hash{};

        do {
            fill_string_sequential(guess);
            MD5(
                reinterpret_cast<const unsigned char*>(guess.c_str()),
                guess.size(),
                reinterpret_cast<unsigned char*>(&guess_hash[0])
            );
        } while (guess_hash != m_target_hash);

        return guess;
    }
};

#endif //HASHCOLLISION_ACTIVITY_MD5COLLIDER_HPP
