#pragma once
#include "User.h"

class Client : public User{
public:
	Client(const std::string& login,
		const std::string& passwordHash)
		: User(login, passwordHash, MANAGER) {}
};