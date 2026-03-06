#pragma once
#include "User.h"

class Client : public User {
public:
	Client(const std::string login,
		const std::string passwordHash)
		: User(login, passwordHash, Role::CLIENT),
		  approved_(false)
	{}

	bool isApproved() const { return approved_; }
	void Approve() { approved_ = true; }
private:
	bool approved_;
};