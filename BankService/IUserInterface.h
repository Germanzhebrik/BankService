#pragma once
#include "User.h"
#include "IBaseInterface.h"

class IUserInterface : virtual public IBaseInterface<User>{
public:
	virtual std::vector<std::unique_ptr<User>> findByRole(Role role) const = 0;
	virtual std::unique_ptr<User> findByLogin(const std::string& login) const = 0;
	virtual std::vector<std::unique_ptr<User>> findUnapprovedClients() const = 0;
};