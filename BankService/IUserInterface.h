#pragma once
#include "User.h"
#include "IBaseInterface.h"

class IUserInterface : public IBaseInterface<User>{
public:
	virtual std::vector<std::unique_ptr<User>> findByRole(Role role) = 0;
	virtual std::unique_ptr<User> findByLogin(const std::string& ID) = 0;
};