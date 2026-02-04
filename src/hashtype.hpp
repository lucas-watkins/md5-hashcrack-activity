//
// Created by lucas on 2/3/26.
//

#ifndef HASHCOLLISION_ACTIVITY_HASHTYPE_HPP
#define HASHCOLLISION_ACTIVITY_HASHTYPE_HPP
#include <array>
#include <openssl/md5.h>

using hash_t = std::array<char, MD5_DIGEST_LENGTH>;

#endif //HASHCOLLISION_ACTIVITY_HASHTYPE_HPP