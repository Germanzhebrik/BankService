#pragma once

#include "IBaseInterface.h"
#include "Bank.h"

class IBankInterface : virtual public IBaseInterface<Bank> {
public:
	virtual std::unique_ptr<Bank> findByName(const std::string& name) const = 0;
};