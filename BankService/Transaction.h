#pragma once
#include "UUID.h"
#include <ctime>

enum TransactionType {
	TRANSFER,
	SALARY,
	DEPOSIT_ACCUMULATION
};

class Transaction{
public:
	Transaction(const std::string& id,
		const std::string& fromId,
		const std::string& toId,
		double amount,
		const std::time_t& timestamp,
		TransactionType type)
		: id_(id), fromId_(fromId), toId_(toId),
		amount_(amount), timestamp_(timestamp),
		type_(type) {}
	Transaction(const std::string& fromId,
		const std::string& toId,
		double amount, TransactionType type)
		: Transaction(UUID::generate(), fromId, toId, amount, std::time_t(nullptr), type) {}

	std::string getId() const noexcept { return id_; }

private:
	std::string id_;
	std::string fromId_;
	std::string toId_;
	double amount_;
	std::time_t timestamp_;
	TransactionType type_;
};
