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
	Transaction(std::string id,
		std::string fromId,
		std::string toId,
		double amount,
		std::time_t timestamp,
		TransactionType type)
		: id_(std::move(id)), fromId_(std::move(fromId)), toId_(std::move(toId)),
		amount_(amount), timestamp_(std::move(timestamp)),
		type_(type) {}
	Transaction(std::string fromId,
		std::string toId,
		double amount, TransactionType type)
		: Transaction(MYUUID::generate(), std::move(fromId), std::move(toId), amount, std::time(nullptr), type) { }

	const std::string& getId() const noexcept { return id_; }
	const std::string& getFromId() const noexcept { return fromId_; }
	const std::string& getToId() const noexcept { return toId_; }
	double getAmount() const noexcept { return amount_; }
	std::time_t getTimestamp() const noexcept { return timestamp_; }
	TransactionType getTransactionType() const noexcept { return type_; }
private:
	std::string id_;
	std::string fromId_;
	std::string toId_;
	double amount_;
	std::time_t timestamp_;
	TransactionType type_;
};
