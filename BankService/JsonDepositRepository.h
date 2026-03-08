#pragma once
#include "JsonRepositoryBase.h"
#include "IDepositInterface.h"
#include "DepositMapper.h"

class JsonDepositRepository : public JsonRepositoryBase<Deposit, DepositMapper>, public IDepositInterface {
public:
    explicit JsonDepositRepository(std::string dbDir)
        : JsonRepositoryBase(std::move(dbDir) + "/deposits.json") {
    }

    std::vector<std::unique_ptr<Deposit>> findClientDeposits(const std::string& clientID) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<Deposit>> result;
        for (const auto& d : data_) {
            if (d->getClientId() == clientID) result.push_back(clone(*d));
        }
        return result;
    }
};