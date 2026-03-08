#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "Transaction.h"
#include "EnumUtils.h"

class TransactionMapper {
public:
	static nlohmann::json toJson(const Transaction& trans) {
		return nlohmann::json{
			{"id", trans.getId() },
			{"fromId", trans.getFromId()},
			{"toId", trans.getToId()},
			{"amount", trans.getAmount()},
			{"timestamp", static_cast<long long>(trans.getTimestamp())},
			{"type", TransactionTypeUtils::transactionTypeToString(trans.getTransactionType()) }
		};
	}

	static std::unique_ptr<Transaction> fromJson(const nlohmann::json& j) {
		try {
			return std::make_unique<Transaction>(
				j.at("id").get<std::string>(),
				j.at("fromId").get<std::string>(),
				j.at("toId").get<std::string>(),
				j.at("amount").get<double>(),
				static_cast<std::time_t>(j.at("timestamp").get<long long>()),
				TransactionTypeUtils::stringToTransactionType(j.at("type"))
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("Transaction JSON parsing error: " + std::string(e.what()));
		}
	}
};