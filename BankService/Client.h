#pragma once
#include <utility>
#include "User.h"

class Client : public User {
public:
	Client(std::string id,
		std::string login,
		std::string passwordHash,
		std::string salt, bool approved)
		: User(std::move(id), std::move(login), std::move(passwordHash), std::move(salt), Role::CLIENT),
		  approved_(approved)
	{}
	Client(std::string login,
		std::string passwordHash,
		std::string salt)
		: Client(MYUUID::generate(), std::move(login), std::move(passwordHash), std::move(salt), false) {
	}

	bool isApproved() const { return approved_; }
	void approve() { approved_ = true; }
private:
	bool approved_;
};