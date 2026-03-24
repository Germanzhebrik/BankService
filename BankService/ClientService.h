#pragma once
#include "StorageContext.h"
#include "BankingService.h"

class ClientService {
private:
	StorageContext& storage_;
	BankingService& banking_;
public:
	explicit ClientService(StorageContext& storage, BankingService& banking) : storage_(storage), banking_(banking) {}
	std::vector<std::unique_ptr<Bank>> getAllBanks() const {
		return storage_.getBanks().findAll();
	}
	void openAccount(const std::string& clientId, const std::string& bankId) {
		if (!storage_.getBanks().findById(bankId))
			throw std::runtime_error("Bank not found");
		
		Account newAcc(clientId, bankId);
		storage_.getAccounts().save(newAcc);
		storage_.getLogs().save(LogEntry(clientId, "Open new account in bank " + storage_.getBanks().findById(bankId)->getName()));
	}
	void closeAccount(const std::string& clientId, const std::string& accountId) {
		auto acc = storage_.getAccounts().findById(accountId);
		if (!acc)
			throw std::runtime_error("Account not found");
		if (acc->getClientId() != clientId)
			throw std::runtime_error("Access denied, this is not your account");
		
		acc->close();
		storage_.getAccounts().save(*acc);

		storage_.getLogs().save(LogEntry(clientId, "Account closed"));
	}
	void transfer(const std::string& clientId, const std::string& fromId, const std::string& toId, double amount) {
		banking_.transfer(clientId, fromId, toId, amount);
	}
	std::vector<std::unique_ptr<Transaction>> getMyHistory(const std::string& clientId) const{
		return storage_.getTransactions().findAllIdTransactions(clientId);
	}
	void openDeposit(const std::string& clientId, const std::string& bankId, double initialAmount) {
		auto bank = storage_.getBanks().findById(bankId);
		if (!bank)
			throw std::runtime_error("Bank not found");
		if (initialAmount < 0)
			throw std::runtime_error("Wrong initial amount");

		Deposit doDep(clientId, bankId, bank->getInterestRate(), initialAmount);

		storage_.getDeposits().save(doDep);
		storage_.getLogs().save(LogEntry(clientId, "Open new deposit in bank " + bank->getName()));
	}
	void closeDeposit(const std::string& clientId, const std::string& depositId) {
		auto deposit = storage_.getDeposits().findById(depositId);
		if (!deposit)
			throw std::runtime_error("Deposit not found");
		if (clientId != deposit->getClientId())
			throw std::runtime_error("Access denied, this is not your deposit");

		deposit->close();
		storage_.getDeposits().save(*deposit);
		storage_.getLogs().save(LogEntry(clientId, "Deposit closed"));
	}
	std::vector<std::unique_ptr<Enterprise>> getClientAvailableEnterprises(const std::string& clientId) const {
		return storage_.getEnterprises().findAvailableForClientEnterprises(clientId);
	}
	std::vector<std::unique_ptr<Account>> getClientAccounts(const std::string& clientId) const {
		return storage_.getAccounts().findByClientId(clientId);
	}
	std::vector<std::unique_ptr<Deposit>> getClientDeposits(const std::string& clientId) const {
		return storage_.getDeposits().findClientDeposits(clientId);
	}
	void createSalaryRequest(const std::string& clientId, const std::string& enterpriseId) {
		auto ent = storage_.getEnterprises().findById(enterpriseId);
		if (!ent)
			throw std::runtime_error("Enterprise not found");
		SalaryRequest req(clientId, enterpriseId, ent->getSalaryAmount());
		storage_.getSalaryRequests().save(req);
		storage_.getLogs().save(LogEntry(clientId, "Apply for enterprise: " + enterpriseId));
	}
	void claimSalary(const std::string& clientId, const std::string& requestId, const std::string& targetAccId) {
		auto req = storage_.getSalaryRequests().findById(requestId);
		if (!req)
			throw std::runtime_error("Request not found");
		if (req->getClientId() != clientId)
			throw std::runtime_error("Access denied, this is not your salary request");
		if (req->getStatus() != SalaryRequestStatus::APPROVED)
			throw std::runtime_error("Request is not approved yet");

		auto enterprise = storage_.getEnterprises().findById(req->getEnterpriseId());
		std::string entName = enterprise ? enterprise->getName() : "Unknown enterprise";

		banking_.proccessSalaryPayout(targetAccId, enterprise->getSalaryAmount(), entName);
		req->setStatus(SalaryRequestStatus::PAID);
		storage_.getSalaryRequests().save(*req);
	}
};