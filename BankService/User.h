#pragma once
#include <string>
#include "UUID.h"

enum Role {
	CLIENT,
	MANAGER,
	ADMIN
};

class User {
public:
	User(const std::string& login,
		const std::string passwordHash,
		Role role)
		: id_(UUID::generate()),
		login_(login),
		passwordHash_(passwordHash),
		role_(role)
	{}

	virtual ~User() = default;

	std::string GetId() const { return id_; }
	std::string GetLogin() const { return login_; }
	Role getRole() const { return role_; }
protected:
	std::string id_;
	std::string login_;
	std::string passwordHash_;
	Role role_;
};