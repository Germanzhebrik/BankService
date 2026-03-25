#pragma once
#include <utility>
#include "User.h"

class Manager : public User{
public:
	Manager(std::string id,
		std::string login,
		std::string passwordHash,
		std::string salt)
		: User(std::move(id), std::move(login), std::move(passwordHash), std::move(salt), MANAGER) {}
	Manager(std::string login,
		std::string passwordHash,
		std::string salt)
		: Manager(MYUUID::generate(), std::move(login), std::move(passwordHash), std::move(salt)) {}
};