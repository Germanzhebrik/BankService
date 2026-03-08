#pragma once
#include "IBaseInterface.h"
#include "Deposit.h"

class IDepositInterface : public IBaseInterface<Deposit>{
public:
	virtual std::vector<std::unique_ptr<Deposit>> findClientDeposits(const std::string& clientID) = 0;
};