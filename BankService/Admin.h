#pragma once
#include <utility>
#include "User.h"

class Admin : public User {
public:
	Admin(std::string id,
		std::string login,
		std::string passwordHash) 
		: User(std::move(id), std::move(login), std::move(passwordHash), ADMIN) {}
	Admin(std::string login,
		std::string passwordHash)
		: Admin(MYUUID::generate(), std::move(login), std::move(passwordHash)) {}
};