#pragma once
#include "JsonRepositoryBase.h"
#include "ITransactionInterface.h"
#include "TransactionMapper.h"

class JsonTransactionRepository : public JsonRepositoryBase<Transaction, TransactionMapper>, public ITransactionInterface {
public:
    explicit JsonTransactionRepository(std::string dbDir)
        : JsonRepositoryBase(std::move(dbDir) + "/transactions.json") {
    }

    std::vector<std::unique_ptr<Transaction>> findToIdTransactions(const std::string& ID) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<Transaction>> result;
        for (const auto& t : this->data_) {
            if (t->getToId() == ID) result.push_back(clone(*t));
        }
        return result;
    }
    std::vector<std::unique_ptr<Transaction>> findFromIdTransactions(const std::string& ID) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<Transaction>> result;
        for (const auto& t : this->data_) {
            if (t->getFromId() == ID) result.push_back(clone(*t));
        }
        return result;
    }
    std::vector<std::unique_ptr<Transaction>> findAllIdTransactions(const std::string& ID) const override {
        std::shared_lock lock(this->mutex_);
        std::vector<std::unique_ptr<Transaction>> result;
        for (const auto& t : this->data_) {
            if (t->getFromId() == ID) result.push_back(clone(*t));
            else if (t->getToId() == ID) result.push_back(clone(*t));
        }
        return result;
    }
};