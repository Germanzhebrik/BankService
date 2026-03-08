#pragma once
#include "User.h"

class Client : public User {
public:
	Client(const std::string& id,
		const std::string login,
		const std::string passwordHash, bool approved)
		: User(id, login, passwordHash, Role::CLIENT),
		  approved_(approved)
	{}
	Client(const std::string login,
		const std::string passwordHash)
		: Client(UUID::generate(), login, passwordHash, false) {}

	bool isApproved() const { return approved_; }
	void Approve() { approved_ = true; }
private:
	bool approved_;
};