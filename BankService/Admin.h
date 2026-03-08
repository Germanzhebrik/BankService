#pragma once
#include "User.h"

class Admin : public User {
	Admin(const std::string id,
		const std::string& login,
		const std::string& passwordHash) 
		: User(id, login, passwordHash, ADMIN) {}
	Admin(const std::string& login,
		const std::string& passwordHash)
		: Admin(UUID::generate(), login, passwordHash) {}
};