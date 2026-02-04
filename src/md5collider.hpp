//
// Created by lucas on 1/28/26.
//

#ifndef HASHCOLLISION_ACTIVITY_MD5COLLIDER_HPP
#define HASHCOLLISION_ACTIVITY_MD5COLLIDER_HPP

#include <thread>
#include <mutex>
#include <random>
#include <string>
#include <openssl/md5.h>

class md5collider {
    std::mutex m_mutex;
    std::vector<std::thread> m_threads;
    std::string m_target_hash;
    std::string m_collision_string;
    std::string m_guess;
    bool m_collision_found;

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

    void find_collision_hash() {
        while (!is_collision_found()) {
            thread_local std::string guess{};
            thread_local std::string guess_hash(16, '\0');

            //std::cout << std::this_thread::get_id() << '\n';

            m_mutex.lock();
            fill_string_sequential(guess);
            m_mutex.unlock();

            MD5(
                reinterpret_cast<const unsigned char*>(&guess[0]),
                guess.size(),
                reinterpret_cast<unsigned char*>(&guess_hash[0])
            );

            m_mutex.lock();
            if (m_target_hash == guess_hash) {
                m_collision_string = guess;
                m_collision_found = true;
            }
            m_mutex.unlock();
        }
    }

    bool is_collision_found() {
        std::scoped_lock lock{m_mutex};
        return m_collision_found;
    }

public:
    explicit md5collider(std::string target_hash) :
        m_mutex{},
        m_threads{},
        m_target_hash{std::move(target_hash)},
        m_collision_string{},
        m_guess{" "},
        m_collision_found{false} {}

    [[nodiscard]] const std::string& target_hash() const {
        return m_target_hash;
    }

    [[nodiscard]] const std::string& get_collison_hash() {
        const std::size_t num_threads{std::thread::hardware_concurrency()};

        m_threads.reserve(num_threads);

        for (std::size_t i = 0; i < num_threads; ++i) {
            m_threads.emplace_back(&md5collider::find_collision_hash, this);
            m_threads[i].detach();
        }

        while (!is_collision_found()) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }

        return m_collision_string;
    }
};

#endif //HASHCOLLISION_ACTIVITY_MD5COLLIDER_HPP
