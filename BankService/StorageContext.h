#pragma once
#include <filesystem>
#include <string>
#include <memory>
#include "JsonAccountRepository.h"
#include "JsonBankRepository.h"
#include "JsonDepositRepository.h"
#include "JsonEnterpriseRepository.h"
#include "JsonLogEntryRepository.h"
#include "JsonSalaryRequestRepository.h"
#include "JsonTransactionRepository.h"
#include "JsonUserRepository.h"

class StorageContext {
private:
	std::string dbDir_;
	std::unique_ptr<IAccountInterface> accounts_;
	std::unique_ptr<IBankInterface> banks_;
	std::unique_ptr<IDepositInterface> deposits_;
	std::unique_ptr<IEnterpriseInterface> enterprises_;
	std::unique_ptr<ILogEntryInterface> logs_;
	std::unique_ptr<ISalaryRequestInterface> salary_requests_;
	std::unique_ptr<ITransactionInterface> transactions_;
	std::unique_ptr<IUserInterface> users_;
	
public:
	explicit StorageContext(std::string dbDir) : dbDir_(std::move(dbDir)){
		if (!std::filesystem::exists(dbDir_))
			std::filesystem::create_directories(dbDir_);

		accounts_ = std::make_unique<JsonAccountRepository>(dbDir_);
		banks_ = std::make_unique<JsonBankRepository>(dbDir_);
		deposits_ = std::make_unique<JsonDepositRepository>(dbDir_);
		enterprises_ = std::make_unique<JsonEnterpriseRepository>(dbDir_);
		logs_ = std::make_unique<JsonLogEntryRepository>(dbDir_);
		salary_requests_ = std::make_unique<JsonSalaryRequestRepository>(dbDir_);
		transactions_ = std::make_unique<JsonTransactionRepository>(dbDir_);
		users_ = std::make_unique<JsonUserRepository>(dbDir_);
	}

	IAccountInterface& getAccounts() const { return *accounts_; }
	IBankInterface& getBanks() const { return *banks_; }
	IDepositInterface& getDeposits() const { return *deposits_; }
	IEnterpriseInterface& getEnterprises() const { return *enterprises_; }
	ILogEntryInterface& getLogs() const { return *logs_; }
	ISalaryRequestInterface& getSalaryRequests() const { return *salary_requests_; }
	ITransactionInterface& getTransactions() const { return *transactions_; }
	IUserInterface& getUsers() const { return *users_; }
};