#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "User.h"
#include "Client.h"
#include "Manager.h"
#include "Admin.h"
#include "RoleUtils.h"

class UserMapper {
public:
	static nlohmann::json toJson(const User& user) {
		nlohmann::json j;

		j["id"] = user.GetId();
		j["login"] = user.GetLogin();
		j["passwordHash"] = user.GetPasswordHash();
		j["role"] = user.getRole();
		if (user.getRole() == Role::CLIENT) {
			const Client& client = dynamic_cast<const Client&>(user);
			j["approved"] = client.isApproved();
		}
		
		return j;
	}

	static std::unique_ptr<User> fromJson(const nlohmann::json& j) {
		std::string id = j.at("id");
		std::string login = j.at("login");
		std::string passHash = j.at("passwordHash");
		Role role = RoleUtils::stringToRole(j.at("role"));

		if (role == Role::CLIENT) {
			bool approved = j.at("approved").get<bool>();
			return std::make_unique<Client>(id, login, passHash, approved);
		}
		else if (role == Role::MANAGER) {
			return std::make_unique<Manager>(id, login, passHash);
		}
		else
			return std::make_unique<Admin>(id, login, passHash);
	}
};