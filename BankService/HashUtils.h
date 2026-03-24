#pragma once
#include "picosha2.h"
#include "random"

class HashUtils {
public:
	static std::string generateSalt(size_t length = 16) {
		const std::string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
		std::random_device rd;
		std::mt19937 generator(rd());
		std::uniform_int_distribution<> distribution(0, characters.size() - 1);

		std::string salt;
		salt.reserve(length);
		for (size_t i = 0; i < length; ++i) {
			salt.push_back(characters[distribution(generator)]);
		}
		return salt;
	}
	static std::string sha256(const std::string& rawSaltPassword) {
		std::vector<unsigned char> hash(picosha2::k_digest_size);
		picosha2::hash256(rawSaltPassword.begin(), rawSaltPassword.end(), hash.begin(), hash.end());
		return picosha2::bytes_to_hex_string(hash.begin(), hash.end());
	}
};