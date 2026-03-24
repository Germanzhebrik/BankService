#pragma once
#include "StorageContext.h"
#include "BankingService.h"

class AdminService {
private:
	StorageContext& storage_;
	BankingService& banking_;
public:
	explicit AdminService(StorageContext& storage, BankingService& banking) : storage_(storage), banking_(banking) {}

	std::vector<std::unique_ptr<LogEntry>> GetAllSystemLogs() const {
		return storage_.getLogs().findAll();
	}

	std::vector<std::unique_ptr<Transaction>> getAllTransactions() const {
		return storage_.getTransactions().findAll();
	}

	void rollbackTransaction(const std::string& adminId, const std::string& transactionId) {
		auto tx = storage_.getTransactions().findById(transactionId);
		if (!tx)
			throw std::runtime_error("Transaction not found");

		switch (tx->getTransactionType())
		{
		case TRANSFER:
			banking_.systemTransfer(
				tx->getToId(),
				tx->getFromId(),
				tx->getAmount(),
				TransactionType::TRANSFER,
				adminId
			);
			break;
		case SALARY: {
			auto acc = storage_.getAccounts().findById(tx->getToId());
			auto dep = storage_.getDeposits().findById(tx->getToId());

			if(!acc && !dep) throw std::runtime_error("Target account for salary rollback not found");

			std::string actualClientId = acc ? acc->getClientId() : dep->getClientId();

			banking_.rollbackSystemPayment(adminId, tx->getToId(), tx->getAmount(), "Salary rollback");

			auto requests = storage_.getSalaryRequests().findClientRequests(actualClientId);
			for (auto& req : requests) {
				if (req->getStatus() == SalaryRequestStatus::PAID && req->getAmount() == tx->getAmount()) {
					req->setStatus(SalaryRequestStatus::APPROVED);
					storage_.getSalaryRequests().save(*req);
					break;
				}
			}
			break;
		}
		case DEPOSIT_ACCUMULATION:
			banking_.rollbackSystemPayment(adminId, tx->getToId(), tx->getAmount(), "Interest accumulation rollback");
			break;
		default:
			break;
		}
		storage_.getLogs().save(LogEntry(adminId, "ROLLBACK EXECUTION: Transaction " + transactionId));
	}
	void undoAccountBlock(const std::string& adminId, const std::string& accountId) {
		auto acc = storage_.getAccounts().findById(accountId);
		if (!acc)
			throw std::runtime_error("Account not found");
		acc->unblock();
		storage_.getAccounts().save(*acc);
		storage_.getLogs().save(LogEntry(adminId, "UNDO Account : " + accountId));
	}
	void removeUser(const std::string& adminId, const std::string& userId) {
		if (storage_.getUsers().remove(userId)) {
			storage_.getLogs().save(LogEntry(adminId, "ROLLBACK User : " + userId));
		}
		else {
			throw std::runtime_error("Failed to remove user");
		}
	}
	void resetSalaryRequest(const std::string& adminId, const std::string& reqId) {
		auto req = storage_.getSalaryRequests().findById(reqId);
		if (!req)
			throw std::runtime_error("Request not found");
		req->setStatus(SalaryRequestStatus::PENDING);
		storage_.getSalaryRequests().save(*req);
		storage_.getLogs().save(LogEntry(adminId, "ROLLBACK: Salary request : " + reqId));
	}
};