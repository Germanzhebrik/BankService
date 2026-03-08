#pragma once
#include "JsonRepositoryBase.h"
#include "ISalaryRequestInterface.h"
#include "SalaryRequestMapper.h"

class JsonSalaryRequestRepository : public JsonRepositoryBase<SalaryRequest, SalaryRequestMapper>, public ISalaryRequestInterface {
public:
    explicit JsonSalaryRequestRepository(std::string dbDir)
        : JsonRepositoryBase(std::move(dbDir) + "/salary_requests.json") {
    }

    std::vector<std::unique_ptr<SalaryRequest>> findClientRequests(const std::string& clientID) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<SalaryRequest>> result;
        for (const auto& r : data_) {
            if (r->getClientId() == clientID) result.push_back(clone(*r));
        }
        return result;
    }

    std::vector<std::unique_ptr<SalaryRequest>> findEnterpriseRequests(const std::string& enterpriseID) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<SalaryRequest>> result;
        for (const auto& r : data_) {
            if (r->getEnterpriseId() == enterpriseID) result.push_back(clone(*r));
        }
        return result;
    }
};