#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "Deposit.h"

class DepositMapper {
public:
	static nlohmann::json toJson(const Deposit& dep) {
		return nlohmann::json{
			{ "id", dep.getId()},
			{ "clientId", dep.getClientId()},
			{ "bankId", dep.getBankId()},
			{ "balance", dep.getBalance() },
			{ "interestRate", dep.getInterestRate() },
			{ "blocked", dep.isBlocked() },
			{ "closed", dep.isClosed() }
		};
	}

	static std::unique_ptr<Deposit> fromJson(const nlohmann::json& j) {
		try {
			double balance = j.at("balance").get<double>();
			if(balance < 0)
				throw std::runtime_error("Incorrect balance in convertation deposit from Json");
			double interestRate = j.at("interestRate").get<double>();
			if(interestRate < 0)
				throw std::runtime_error("Incorrect interest rate in convertation deposit from Json");

			return std::make_unique<Deposit>(
				j.at("id").get<std::string>(),
				j.at("clientId").get<std::string>(),
				j.at("bankId").get<std::string>(),
				balance, interestRate,
				j.at("blocked").get<bool>(),
				j.at("closed").get<bool>()
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("Deposit JSON parsing error: " + std::string(e.what()));
		}
	}
};