#pragma once
#include "Account.h"
#include "IBaseInterface.h"

class IAccountInterface : virtual public IBaseInterface<Account>{
public:
	virtual std::vector<std::unique_ptr<Account>> findByClientId(const std::string& clientId) const = 0;
	virtual std::vector<std::unique_ptr<Account>> findByBankId(const std::string& bankId) const = 0;
};