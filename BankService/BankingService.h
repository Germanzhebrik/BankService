#pragma once
#include "StorageContext.h"
#include "Account.h"
#include "Deposit.h"
#include "Bank.h"
#include "LogEntry.h"

class BankingService {
private:
	StorageContext& storage_;
	void executeSystemWithdrawal(const std::string& targetId, double amount, const std::string& description) {
		auto acc = storage_.getAccounts().findById(targetId);
		auto dep = storage_.getDeposits().findById(targetId);

		if (!acc && !dep) throw std::runtime_error("Target for withdrawal not found");

		if (acc) {
			acc->withdraw(amount);
			storage_.getAccounts().save(*acc);
		}
		else {
			dep->withdraw(amount);
			storage_.getDeposits().save(*dep);
		}

		storage_.getTransactions().save(Transaction(targetId, "SYSTEM", amount, TransactionType::TRANSFER));
		std::string ownerId = acc ? acc->getClientId() : dep->getClientId();
		storage_.getLogs().save(LogEntry(ownerId, "SYSTEM ROLLBACK: " + description));
	}
	void executeSystemPayment(const std::string& targetId, double amount, TransactionType type, const std::string& description) {
		auto acc = storage_.getAccounts().findById(targetId);
		auto dep = storage_.getDeposits().findById(targetId);

		if (!acc && !dep) return;
		bool isBlocked = acc ? acc->isBlocked() : dep->isBlocked();
		bool isClosed = acc ? acc->isClosed() : dep->isClosed();

		if (isBlocked || isClosed) return;

		if (acc) {
			acc->deposit(amount);
			storage_.getAccounts().save(*acc);
		}
		else {
			dep->deposit(amount);
			storage_.getDeposits().save(*dep);
		}

		storage_.getTransactions().save(Transaction("SYSTEM", targetId, amount, type));
		std::string ownerId = acc ? acc->getClientId() : dep->getClientId();
		storage_.getLogs().save(LogEntry(ownerId, description));
	}

	void validateSource(const std::string& clientId, const std::string& sourceId) {
		auto acc = storage_.getAccounts().findById(sourceId);
		auto dep = storage_.getDeposits().findById(sourceId);

		if (!acc && !dep)
			throw std::runtime_error("Funds source not found");
		
		if (clientId == "SYSTEM") return;

		std::string ownerId = acc ? acc->getClientId() : dep->getClientId();
		bool isBlocked = acc ? acc->isBlocked() : dep->isBlocked();
		bool isClosed = acc ? acc->isClosed() : dep->isClosed();

		if (clientId != ownerId)
			throw std::runtime_error("Access denied, this is not your account or deposit");
		if (isBlocked)
			throw std::runtime_error("Account or deposit blocked");
		if (isClosed)
			throw std::runtime_error("Account or deposit closed");
	}
	void executeInternalTransfer(const std::string& fromId, const std::string& toId, double amount, TransactionType type, const std::string& logUserId) {
		auto srcAcc = storage_.getAccounts().findById(fromId);
		auto srcDep = storage_.getDeposits().findById(fromId);
		auto dstAcc = storage_.getAccounts().findById(toId);
		auto dstDep = storage_.getDeposits().findById(toId);

		if (!srcAcc && !srcDep) throw std::runtime_error("Source not found");
		if (!dstAcc && !dstDep) throw std::runtime_error("Destination not found");

		if (srcAcc) srcAcc->withdraw(amount);
		else srcDep->withdraw(amount);

		if (dstAcc) dstAcc->deposit(amount);
		else dstDep->deposit(amount);

		if (srcAcc) storage_.getAccounts().save(*srcAcc);
		else storage_.getDeposits().save(*srcDep);

		if (dstAcc) storage_.getAccounts().save(*dstAcc);
		else storage_.getDeposits().save(*dstDep);

		storage_.getTransactions().save(Transaction(fromId, toId, amount, type));
		storage_.getLogs().save(LogEntry(logUserId, "Transfer executed"));
	}
	void validateAdmin(const std::string& adminId) {
		auto user = storage_.getUsers().findById(adminId);
		if (!user || user->getRole() != Role::ADMIN)
			throw std::runtime_error("Security Alert: Unauthorized access to system operation!");
	}
public:
	explicit BankingService(StorageContext& storage) : storage_(storage){}
	
	void transfer(const std::string& clientId, const std::string& fromId, const std::string& toId, double amount) {
		if (amount <= 0)
			throw std::runtime_error("Amount cant be negative");
		validateSource(clientId, fromId);

		executeInternalTransfer(fromId, toId, amount, TransactionType::TRANSFER, clientId);
	}

	void systemTransfer(const std::string& fromId, const std::string& toId, double amount, TransactionType type, const std::string& adminId) {
		validateAdmin(adminId);

		executeInternalTransfer(fromId, toId, amount, type, adminId);
	}

	void rollbackSystemPayment(const std::string& adminId, const std::string& targetId, double amount, const std::string& reason) {
		validateAdmin(adminId);
		executeSystemWithdrawal(targetId, amount, reason);
	}

	void proccessInterests() {
		auto deposits = storage_.getDeposits().findAll();
		for (auto& dep : deposits) {
			if (!dep->isClosed() && !dep->isBlocked()) {
				double amount = dep->getBalance() * dep->getInterestRate();
				if (amount > 0) {
					executeSystemPayment(
						dep->getClientId(),
						amount,
						TransactionType::DEPOSIT_ACCUMULATION,
						"Deposit accumulation"
					);
				}
			}
		}
	}
	void proccessSalaryPayout(const std::string& targetId, double amount, const std::string enterpriseName) {
		executeSystemPayment(targetId, amount, TransactionType::SALARY, "Salary from " + enterpriseName);
	}
};