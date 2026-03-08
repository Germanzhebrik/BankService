#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "Account.h"

class AccountMapper{
public:
	static nlohmann::json toJson(const Account& acc) {
		return nlohmann::json{
			{ "id", acc.getId()},
			{ "clientId", acc.getClientId() },
			{ "bankId", acc.getBankId() },
			{ "balance", acc.getBalance() },
			{ "blocked", acc.isBlocked() },
			{ "closed", acc.isClosed() }
		};
	}

	static std::unique_ptr<Account> fromJson(const nlohmann::json& j) {
		try {
			double balance = j.at("balance").get<double>();
			if (balance < 0)
				throw std::runtime_error("Incorrect balance in convertation account from Json");

			return std::make_unique<Account>(
				j.at("id").get<std::string>(),
				j.at("clientId").get<std::string>(),
				j.at("bankId").get<std::string>(),
				balance,
				j.at("blocked").get<bool>(),
				j.at("closed").get<bool>()
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("Account JSON parsing error: " + std::string(e.what()));
		}
	}
};