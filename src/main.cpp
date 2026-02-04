#include <iostream>
#include <string>
#include <format>
#include <print>
#include <optional>
#include <array>
#include <cstring>
#include <argparse.hpp>
#include <bitset>
#include <expected>
#include <openssl/md5.h>
#include "md5collider.hpp"

struct cli_args : argparse::Args {
    std::optional<std::string>& collision_target = kwarg(
        "t,collision-target",
        "The value you are trying to find an MD5 hash collision for"
    );

    std::optional<std::string>& unhashed_value = kwarg(
        "h,hash-value",
        "Value you want to run an MD5 hash for"
    );
};

std::expected<char, std::string> to_hex(const char c) {
    if (c >= '0' && c <= '9') {
        return static_cast<char>(c - '0');
    }

    if (c >= 'a' && c <= 'f') {
        return static_cast<char>(c - 'a' + 10);
    }

    if (c >= 'A' && c <= 'F') {
        return static_cast<char>(c - 'A' + 10);
    }

    return std::unexpected("Unexpected character in hash");
}

std::expected<std::string, std::string> parse_to_hash(const std::string& str) {
    if (str.size() > 32) {
        return std::unexpected("Excess characters in hash");
    }

    std::string hash(16, '\0');

    for (std::size_t i{0}; i < str.size(); ++i) {
        std::stringstream ss{};

        if (str.size() % 2 == 1 && i == 0) {
            ss << str[i] << '0';
            hash[i / 2] = static_cast<char>(std::stoul(ss.str(), nullptr, 16));
            ++i;
        } else {
            ss << str[i] << str[i + 1];
            hash[i / 2] = static_cast<char>(std::stoul(ss.str(), nullptr, 16));
            ++i;
        }
    }

    return hash;
}

int main(const int argc, const char* argv[]) {

    auto args{argparse::parse<cli_args>(argc, argv)};

    if (!args.collision_target && !args.unhashed_value) {
        args.help();
        return 0;
    }

    if (args.unhashed_value) {
        std::array<char, MD5_DIGEST_LENGTH> hash{};

        // Write everything to hash array
        MD5(
            reinterpret_cast<const unsigned char*>(args.unhashed_value->c_str()),
            args.unhashed_value->size(),
            reinterpret_cast<unsigned char*>(&hash[0])
        );

        std::ios saved_cout{nullptr};
        saved_cout.copyfmt(saved_cout);

        std::cout << std::hex;
        for (const auto& byte : hash) {
            std::cout << std::setw(2) << std::setfill('0') << static_cast<int>(static_cast<unsigned char>(byte));
        }
        std::cout.copyfmt(saved_cout);
        std::cout << '\n';
    }

    if (args.collision_target && args.collision_target->size() > 32) {
            std::cout << "The hash has the wrong amount of characters ("
            << args.collision_target->size() << "). Should be less than or equal to 32";

        return 0;
    }

    if (args.collision_target) {
        const std::expected hash{parse_to_hash(args.collision_target.value())};

        if (!hash) {
            std::cout << hash.error();
            return 0;
        }

        md5collider collider{*hash};

        std::cout << collider.get_collison_hash() << '\n';
    }

    return 0;
}