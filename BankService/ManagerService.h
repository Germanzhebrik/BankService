#pragma once
#include "StorageContext.h"
#include "BankingService.h"

class ManagerService {
private:
	StorageContext& storage_;
	void logAction(const std::string& managerId, const std::string& action) {
		storage_.getLogs().save(LogEntry(managerId, "Manager action: " + action));
	}
public:
	explicit ManagerService(StorageContext& storage) : storage_(storage){}
	void approveClient(const std::string& managerId, const std::string& clientId) {
		auto user = storage_.getUsers().findById(clientId);
		if (!user || user->getRole() != Role::CLIENT)
			throw std::runtime_error("Client not found");

		auto* client = dynamic_cast<Client*>(user.get());
		if (client) {
			client->approve();
			storage_.getUsers().save(*client);
			logAction(managerId, "Approve client " + clientId);
		}
	}
	std::vector<std::unique_ptr<Enterprise>> getAllEnterprises() const {
		return storage_.getEnterprises().findAll();
	}
	void addEmployeeToEnterprise(const std::string& managerId, const std::string& enterpriseId, const std::string& clientId) {
		auto enterprise = storage_.getEnterprises().findById(enterpriseId);
		if (!enterprise)
			throw std::runtime_error("Enterprise not found");

		auto user = storage_.getUsers().findById(clientId);
		if (!user || user->getRole() != Role::CLIENT)
			throw std::runtime_error("User is not a valid client");
		enterprise->addEmployee(clientId);
		storage_.getEnterprises().save(*enterprise);
		logAction(managerId, "Added client " + clientId + " to enterprise " + enterpriseId);
	}
	void deleteEmployeeFromEnterprise(const std::string& managerId, const std::string& enterpriseId, const std::string& clientId) {
		auto enterprise = storage_.getEnterprises().findById(enterpriseId);
		if (!enterprise)
			throw std::runtime_error("Enterprise not found");
		auto user = storage_.getUsers().findById(clientId);
		if (!user || user->getRole() != Role::CLIENT)
			throw std::runtime_error("User is not a valid client");
		
		enterprise->deleteEmployee(clientId);
		
		storage_.getEnterprises().save(*enterprise);
		logAction(managerId, "Removed client " + clientId + " from enterprise " + enterpriseId);
	}
	void approveSalaryRequest(const std::string& managerId, const std::string& requestId) {
		auto req = storage_.getSalaryRequests().findById(requestId);
		if (!req)
			throw std::runtime_error("Salary request not found");
		if (req->getStatus() != SalaryRequestStatus::PENDING)
			throw std::runtime_error("Salary request is already proccessed");

		req->approve();
		storage_.getSalaryRequests().save(*req);
		std::string logMsg = "Manager [" + managerId + "] APPROVED SalaryRequest [" +
			requestId + "] for Client [" + req->getClientId() + "]";
		storage_.getLogs().save(LogEntry(managerId, logMsg));
	}
	void setAccountLockStatus(const std::string& managerId, const std::string& targetId, bool blocked) {
		auto acc = storage_.getAccounts().findById(targetId);
		auto dep = storage_.getDeposits().findById(targetId);

		if (!acc && !dep)
			throw std::runtime_error("Target account/deposit not found");

		if (acc) {
			blocked ? acc->block() : acc->unblock();
			storage_.getAccounts().save(*acc);
		}
		else {
			blocked ? dep->block() : dep->unblock();
			storage_.getDeposits().save(*dep);
		}

		std::string status = blocked ? "blocked" : "unblocked";
		logAction(managerId, "Set " + status + " status for " + targetId);
	}
	std::vector<std::unique_ptr<Transaction>> getClientTransactionHistory(const std::string& clientId) const {
		return storage_.getTransactions().findAllIdTransactions(clientId);
	}
	std::vector<std::unique_ptr<User>> getPendingClients() const {
		return storage_.getUsers().findUnapprovedClients();
	}
};