#pragma once
#include <string>
#include "User.h"

namespace RoleUtils {

inline Role stringToRole(const std::string& str) {
	if (str == "CLIENT") return Role::CLIENT;
	if (str == "MANAGER") return Role::MANAGER;
	if (str == "ADMIN") return Role::ADMIN;
}

inline std::string roleToString(Role role) {
	switch (role)
	{
	case CLIENT: return "CLIENT";
	case MANAGER: return "MANAGER";
	case ADMIN: return "ADMIN";
	}
	return "UNKNOWN";
}

};