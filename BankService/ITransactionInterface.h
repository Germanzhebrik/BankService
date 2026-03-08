#pragma once
#include "IBaseInterface.h"
#include "Transaction.h"

class ITransactionInterface : virtual public IBaseInterface<Transaction>{
public:
	virtual std::vector<std::unique_ptr<Transaction>> findToIdTransactions(const std::string& ID) const = 0;
	virtual std::vector<std::unique_ptr<Transaction>> findFromIdTransactions(const std::string& ID) const = 0;
};