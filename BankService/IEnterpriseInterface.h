#pragma once
#include "IBaseInterface.h"
#include "Enterprise.h"

class IEnterpriseInterface : virtual public IBaseInterface<Enterprise> {
public:
	virtual std::unique_ptr<Enterprise> findEnterprise(const std::string& name) const = 0;
};