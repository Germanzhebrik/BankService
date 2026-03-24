#pragma once
#include <utility>
#include "User.h"

class Admin : public User {
public:
	Admin(std::string id,
		std::string login,
		std::string passwordHash,
		std::string salt)
		: User(std::move(id), std::move(login), std::move(passwordHash), std::move(salt), ADMIN) {}
	Admin(std::string login,
		std::string passwordHash,
		std::string salt)
		: Admin(MYUUID::generate(), std::move(login), std::move(passwordHash), std::move(salt)) {}
};