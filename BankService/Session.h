#pragma once
#include <string>
#include "User.h"

struct Session {
	bool isAuthenticated = false;
	std::string userId = "";
	Role role;
};