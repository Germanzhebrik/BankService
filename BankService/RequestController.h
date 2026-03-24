#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include "AuthService.h"
#include "ClientService.h"
#include "ManagerService.h"
#include "AdminService.h"
#include "Session.h"

class RequestController {
private:
	AuthService& authService_;
	ClientService& clientService_;
	ManagerService& managerService_;
	AdminService& adminService_;
public:
	explicit RequestController(AuthService& auth, ClientService& cs, ManagerService& ms, AdminService& as) 
		: authService_(auth),
		  clientService_(cs),
		  managerService_(ms),
		  adminService_(as) {}
	std::string execute(const std::string& rawRequest, Session& session) {
		nlohmann::json response = nlohmann::json::object();
		try {
			nlohmann::json req = nlohmann::json::parse(rawRequest);
			std::string action = req.at("action");
			if (action == "login") {
				auto user = authService_.login(req.at("login"), req.at("password"));
				session.isAuthenticated = true;
				session.userId = user->getId();
				session.role = user->getRole();
				response = {
					{"status", "ok"},
					{"data", {
						{"userId", user->getId()},
						{"role", RoleUtils::roleToString(user->getRole())},
						{"login", user->getLogin()},
					}},
				};
				return response.dump();
			}
			else if (action == "register") {
				authService_.Register(req.at("login"), req.at("password"), RoleUtils::stringToRole(req.at("role")));
				response = {
					{"status", "ok"}
				};
				return response.dump();
			}

			if (!session.isAuthenticated) throw std::runtime_error("Unauthorized");

			if (session.role == Role::CLIENT) {
				if (action == "client_get_banks") {
					auto banks = clientService_.getAllBanks();
					nlohmann::json data = nlohmann::json::array();
					for (const auto& bank : banks) {
						data.push_back({
							{"id", bank->getId()},
							{"name", bank->getName()},
							{"rate", bank->getInterestRate()}
							});
					}
					response = {
							{"status", "ok"},
							{"data", data},
					};
				}
				else if (action == "client_open_account") {
					clientService_.openAccount(session.userId, req.at("bankId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "client_close_account") {
					clientService_.closeAccount(session.userId, req.at("accountId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "client_get_my_accounts") {
					auto accounts = clientService_.getClientAccounts(session.userId);
					nlohmann::json data = nlohmann::json::array();
					for (const auto& account : accounts) {
						data.push_back({
							{"id", account->getId()},
							{"balance", account->getBalance()},
							{"blocked", account->isBlocked()},
							{"closed", account->isClosed()}
							});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "client_open_deposit") {
					clientService_.openDeposit(session.userId, req.at("bankId"), req.at("amount"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "client_close_deposit") {
					clientService_.closeDeposit(session.userId, req.at("depositId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "client_get_my_deposits") {
					auto deposits = clientService_.getClientDeposits(session.userId);
					nlohmann::json data = nlohmann::json::array();
					for (const auto& deposit : deposits) {
						data.push_back({
							{"id", deposit->getId()},
							{"amount", deposit->getBalance()},
							{"rate", deposit->getInterestRate()},
							{"blocked", deposit->isBlocked()},
							{"closed", deposit->isClosed()}
							});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "client_transfer") {
					clientService_.transfer(session.userId, req.at("fromId"), req.at("toId"), req.at("amount"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "client_get_history") {
					auto transactions = clientService_.getMyHistory(session.userId);
					nlohmann::json data = nlohmann::json::array();
					for (const auto& tx : transactions){
						data.push_back({
							{"from", tx->getFromId()},
							{"to", tx->getToId()},
							{"amount", tx->getAmount()}
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "client_get_enterprises") {
					auto enterprises = clientService_.getClientAvailableEnterprises(session.userId);
					nlohmann::json data = nlohmann::json::array();
					for (const auto& enterprise : enterprises) {
						data.push_back({
							{"id", enterprise->getId()},
							{"name", enterprise->getName()},
							{"salary", enterprise->getSalaryAmount()},
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "client_request_salary") {
					clientService_.createSalaryRequest(session.userId, req.at("enterpriseId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "client_claim_salary") {
					clientService_.claimSalary(session.userId, req.at("requestId"), req.at("targetAccId"));
					response = {
						{"status", "ok"},
					};
				}
				else {
					throw std::runtime_error("Unknown client action");
				}
			}
			else if(session.role == Role::MANAGER){
				if (action == "manager_get_pending_clients") {
					auto clients = managerService_.getPendingClients();
					nlohmann::json data = nlohmann::json::array();
					for (const auto& client : clients) {
						data.push_back({
							{"id", client->getId()},
							{"login", client->getLogin()},
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "manager_approve_client") {
					managerService_.approveClient(session.userId, req.at("clientId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "manager_get_enterprises") {
					auto enterprises = managerService_.getAllEnterprises();
					nlohmann::json data = nlohmann::json::array();
					for (const auto& enterprise : enterprises) {
						data.push_back({
							{"id", enterprise->getId()},
							{"name", enterprise->getName()},
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "manager_add_employee") {
					managerService_.addEmployeeToEnterprise(session.userId, req.at("enterpriseId"), req.at("clientId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "manager_remove_employee") {
					managerService_.deleteEmployeeFromEnterprise(session.userId, req.at("enterpriseId"), req.at("clientId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "manager_approve_salary") {
					managerService_.approveSalaryRequest(session.userId, req.at("requestId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "manager_set_lock") {
					managerService_.setAccountLockStatus(session.userId, req.at("targetId"), req.at("blocked"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "manager_get_client_history") {
					auto history = managerService_.getClientTransactionHistory(req.at("clientId"));
					nlohmann::json data = nlohmann::json::array();
					for (const auto& tx : history) {
						data.push_back({
							{"from", tx->getFromId()},
							{"to", tx->getToId()},
							{"amount", tx->getAmount()}
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else {
					throw std::runtime_error("Unknown manager action");
				}
			}
			else if (session.role == Role::ADMIN) {
				if (action == "admin_get_logs") {
					auto logs = adminService_.GetAllSystemLogs();
					nlohmann::json data = nlohmann::json::array();
					for (const auto& log : logs) {
						data.push_back({
							{"userId", log->getUserId()},
							{"action", log->getAction()},
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "admin_get_transactions") {
					auto transactions = adminService_.getAllTransactions();
					nlohmann::json data = nlohmann::json::array();
					for (const auto& tx : transactions) {
						data.push_back({
							{"id", tx->getId()},
							{"from", tx->getFromId()},
							{"to", tx->getToId()},
							{"amount", tx->getAmount()},
							{"time", (long long)tx->getTimestamp()},
							{"type", TransactionTypeUtils::transactionTypeToString(tx->getTransactionType())},
						});
					}
					response = {
						{"status", "ok"},
						{"data", data},
					};
				}
				else if (action == "admin_rollback_tx") {
					adminService_.rollbackTransaction(session.userId, req.at("txId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "admin_undo_block") {
					adminService_.undoAccountBlock(session.userId, req.at("accountId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "admin_remove_user") {
					adminService_.removeUser(session.userId, req.at("userId"));
					response = {
						{"status", "ok"},
					};
				}
				else if (action == "admin_reset_salary") {
					adminService_.resetSalaryRequest(session.userId, req.at("reqId"));
						response = {
						{"status", "ok"},
					};
				}
				else {
					throw std::runtime_error("Unknown admin action");
				}
			}
		}
		catch (const std::exception& e) {
			response = {
				{"status", "error"},
				{"message", e.what()},
			};
		}
		catch (...) {
			response = {
				{"status", "error"},
				{"message", "Unknown critical error"},
			};
		}
		return response.dump();
	}
};