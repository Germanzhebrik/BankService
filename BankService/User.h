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
	User(std::string id,
		std::string login,
		std::string passwordHash,
		std::string salt,
		Role role)
		: id_(std::move(id)),
		login_(std::move(login)),
		passwordHash_(std::move(passwordHash)),
		salt_(std::move(salt)),
		role_(role)
	{}
	User(std::string login,
		std::string passwordHash,
		std::string salt,
		Role role)
		: id_(MYUUID::generate()),
		login_(std::move(login)),
		passwordHash_(std::move(passwordHash)),
		salt_(std::move(salt)),
		role_(role)
	{}

	virtual ~User() = default;

	const std::string& getId() const noexcept { return id_; }
	const std::string& getLogin() const noexcept { return login_; }
	const std::string& getPasswordHash() const noexcept { return passwordHash_; }
	const std::string& getSalt() const noexcept { return salt_; }
	Role getRole() const noexcept { return role_; }
protected:
	std::string id_;
	std::string login_;
	std::string passwordHash_;
	std::string salt_;
	Role role_;
};