#pragma once
#include "IBaseInterface.h"
#include "Enterprise.h"

class IEnterpriseInterface : virtual public IBaseInterface<Enterprise> {
public:
	virtual std::unique_ptr<Enterprise> findEnterpriseByName(const std::string& name) const = 0;
	virtual std::vector<std::unique_ptr<Enterprise>> findAvailableForClientEnterprises(const std::string& clientdId) const = 0;
};