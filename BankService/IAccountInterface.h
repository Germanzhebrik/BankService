#pragma once
#include "Account.h"
#include "IBaseInterface.h"

class IAccountInterface : public IBaseInterface<Account>{
public:
	virtual std::vector<std::unique_ptr<Account>> findByClientId(const std::string& clientId) = 0;
	virtual std::vector<std::unique_ptr<Account>> findByBankId(const std::string& bankId) = 0;
};