#pragma once
#include <utility>
#include "User.h"

class Manager : public User{
public:
	Manager(std::string id,
		std::string login,
		std::string passwordHash)
		: User(std::move(login), std::move(passwordHash), MANAGER) {}
	Manager(std::string login,
		std::string passwordHash)
		: Manager(UUID::generate(), std::move(login), std::move(passwordHash)) {}
};