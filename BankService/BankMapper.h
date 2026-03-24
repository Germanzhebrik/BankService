#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "Bank.h"

class BankMapper {
public:
	static nlohmann::json toJson(const Bank& bank) {
		return nlohmann::json{
			{"id", bank.getId() },
			{"name", bank.getName() },
			{"interestRate", bank.getInterestRate() }
		};
	}

	static std::unique_ptr<Bank> fromJson(const nlohmann::json& j) {
		try {
			return std::make_unique<Bank>(
				j.at("id").get<std::string>(),
				j.at("name").get<std::string>(),
				j.at("interestRate").get<double>()
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("Bank JSON parsing error: " + std::string(e.what()));
		}
	}
};