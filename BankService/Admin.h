#pragma once
#include "User.h"

class Admin : public User {
	Admin(const std::string& login,
		const std::string& passwordHash) 
		: User(login, passwordHash, ADMIN) {}
};