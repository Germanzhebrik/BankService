#pragma once
#include "JsonRepositoryBase.h"
#include "IAccountInterface.h"
#include "AccountMapper.h"

class JsonAccountRepository : public JsonRepositoryBase<Account, AccountMapper>, public IAccountInterface {
public:
	explicit JsonAccountRepository(std::string dbDir)
		: JsonRepositoryBase(std::move(dbDir) + "/accounts.json") {}
	
	std::vector<std::unique_ptr<Account>> findByClientId(const std::string& clientId) const override {
		std::shared_lock lock(this->mutex_);
		
		std::vector<std::unique_ptr<Account>> result;
		for (const auto& item : this->data_) {
			if (item->getClientId() == clientId)
				result.push_back(clone(*item));
		}
		return result;
	}
	std::vector<std::unique_ptr<Account>> findByBankId(const std::string& bankId) const override {
		std::shared_lock lock(this->mutex_);

		std::vector<std::unique_ptr<Account>> result;
		for (const auto& item : this->data_) {
			if (item->getBankId() == bankId)
				result.push_back(clone(*item));
		}
		return result;
	}
};