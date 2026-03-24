#pragma once
#include <exception>
#include "StorageContext.h"
#include "HashUtils.h"
#include "EnumUtils.h"
#include "Client.h"
#include "Manager.h"
#include "Admin.h"
#include "LogEntry.h"

class AuthService {
private:
	StorageContext& storage_;
public:
	explicit AuthService(StorageContext& storage)
		: storage_(storage) {}
	void Register(const std::string& login, const std::string& rawPassword, Role role) {
		if (rawPassword.length() < 6)
			throw std::runtime_error("Too short password");
		if (storage_.getUsers().findByLogin(login))
			throw std::runtime_error("Login used");
		std::string salt = HashUtils::generateSalt();

		std::string hash = HashUtils::sha256(rawPassword + salt);

		std::unique_ptr<User> newUser;

		switch (role)
		{
		case CLIENT:
			newUser = std::make_unique<Client>(login, hash, salt);
			break;
		case MANAGER:
			newUser = std::make_unique<Manager>(login, hash, salt);
			break;
		case ADMIN:
			newUser = std::make_unique<Admin>(login, hash, salt);
			break;
		default:
			break;
		}
		storage_.getUsers().save(*newUser);
		storage_.getLogs().save(LogEntry(newUser->getId(), "User registered as " + RoleUtils::roleToString(role)));
	}

	std::unique_ptr<User> login(const std::string& login, const std::string& rawPassword) {
		auto user = storage_.getUsers().findByLogin(login);
		if (!user)
			throw std::runtime_error("Invalid credentials");

		std::string inputPassHash = HashUtils::sha256(rawPassword + user->getSalt());
		if (inputPassHash != user->getPasswordHash())
			throw std::runtime_error("Invalid credentials");
		
		if (user->getRole() == Role::CLIENT) {
			auto* client = dynamic_cast<Client*>(user.get());	
			if (client && !client->isApproved())
				throw std::runtime_error("Client is not approved");
		}
		storage_.getLogs().save(LogEntry(user->getId(), "User logged in"));
		return user;
	}
};