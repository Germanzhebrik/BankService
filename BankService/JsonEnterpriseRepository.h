#pragma once
#include "JsonRepositoryBase.h"
#include "IEnterpriseInterface.h"
#include "EnterpriseMapper.h"

class JsonEnterpriseRepository : public JsonRepositoryBase<Enterprise, EnterpriseMapper>, public IEnterpriseInterface {
public:
    explicit JsonEnterpriseRepository(std::string dbDir)
        : JsonRepositoryBase(std::move(dbDir) + "/enterprises.json") {
    }

    std::unique_ptr<Enterprise> findEnterpriseByName(const std::string& name) const override {
        std::shared_lock lock(this->mutex_);
        auto it = std::find_if(data_.begin(), data_.end(),
            [&name](const auto& e) { return e->getName() == name; });
        return (it != data_.end()) ? clone(**it) : nullptr;
    }
    std::vector<std::unique_ptr<Enterprise>> findAvailableForClientEnterprises(const std::string& clientId) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<Enterprise>> result;

        for (const auto& enterprise : this->data_) {
            const auto& employeeIds = enterprise->getEmployeeIds();
            
            auto it = std::find(employeeIds.begin(), employeeIds.end(), clientId);

            if (it != employeeIds.end()) result.push_back(this->clone(*enterprise));
        }
        return result;
    }
};