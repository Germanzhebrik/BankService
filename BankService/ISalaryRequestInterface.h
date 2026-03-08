#pragma once
#include "IBaseInterface.h"
#include "SalaryRequest.h"

class ISalaryRequestInterface : public IBaseInterface<SalaryRequest> {
public:
	virtual std::vector<std::unique_ptr<SalaryRequest>> findClientRequests(const std::string& clientID) = 0;
	virtual std::vector<std::unique_ptr<SalaryRequest>> findEnterpriseRequests(const std::string& enterpriseID) = 0;
};