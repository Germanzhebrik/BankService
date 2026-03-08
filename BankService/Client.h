#pragma once
#include <utility>
#include "User.h"

class Client : public User {
public:
	Client(std::string id,
		std::string login,
		std::string passwordHash, bool approved)
		: User(std::move(id), std::move(login), std::move(passwordHash), Role::CLIENT),
		  approved_(approved)
	{}
	Client(std::string login,
		std::string passwordHash)
		: Client(MYUUID::generate(), std::move(login), std::move(passwordHash), false) {}

	bool isApproved() const { return approved_; }
	void Approve() { approved_ = true; }
private:
	bool approved_;
};