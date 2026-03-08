#pragma once
#include "JsonRepositoryBase.h"
#include "IBankInterface.h"
#include "BankMapper.h"

class JsonBankRepository : public JsonRepositoryBase<Bank, BankMapper>, public IBankInterface {
public:
    explicit JsonBankRepository(std::string dbDir)
        : JsonRepositoryBase(std::move(dbDir) + "/banks.json") {
    }

    std::unique_ptr<Bank> findByName(const std::string& name) const override {
        std::shared_lock lock(this->mutex_);
        auto it = std::find_if(data_.begin(), data_.end(),
            [&name](const auto& b) { return b->getName() == name; });
        return (it != data_.end()) ? clone(**it) : nullptr;
    }
};