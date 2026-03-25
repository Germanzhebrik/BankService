#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "User.h"
#include "Client.h"
#include "Manager.h"
#include "Admin.h"
#include "EnumUtils.h"

class UserMapper {
public:
	static nlohmann::json toJson(const User& user) {
		nlohmann::json j = {
			{"id", user.getId()},
			{"login", user.getLogin()},
			{"passwordHash", user.getPasswordHash()},
			{"salt", user.getSalt()},
			{"role", RoleUtils::roleToString(user.getRole())}
		};

		if (user.getRole() == Role::CLIENT) {
			const Client& client = dynamic_cast<const Client&>(user);
			j["approved"] = client.isApproved();
		}

		return j;
	}

	static std::unique_ptr<User> fromJson(const nlohmann::json& j) {
		try {
			Role role = RoleUtils::stringToRole(j.at("role").get<std::string>());
			if (role == Role::CLIENT) {
				return std::make_unique<Client>(
					j.at("id").get<std::string>(),
					j.at("login").get<std::string>(),
					j.at("passwordHash").get<std::string>(),
					j.at("salt").get<std::string>(),
					j.at("approved").get<bool>()
				);
			}
			else if (role == Role::MANAGER) {
				return std::make_unique<Manager>(
					j.at("id").get<std::string>(),
					j.at("login").get<std::string>(),
					j.at("passwordHash").get<std::string>(),
					j.at("salt").get<std::string>()
				);
			}
			else
				return std::make_unique<Admin>(
					j.at("id").get<std::string>(),
					j.at("login").get<std::string>(),
					j.at("passwordHash").get<std::string>(),
					j.at("salt").get<std::string>()
				);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("User JSON parsing error: " + std::string(e.what()));
		}
	}
};