#pragma once
#include "User.h"

class Manager : public User{
public:
	Manager(const std::string& id,
		const std::string& login,
		const std::string& passwordHash)
		: User(login, passwordHash, MANAGER) {}
	Manager(const std::string& login,
		const std::string& passwordHash)
		: Manager(UUID::generate(), login, passwordHash) {}
};