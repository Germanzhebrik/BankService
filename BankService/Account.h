#pragma once
#include <utility>
#include <stdexcept>
#include "UUID.h"

class Account {
public:
	// Persistence ctor
	Account(std::string id,
		std::string clientId,
		std::string bankId,
		double balance,
		bool blocked, bool closed)
		: id_(std::move(id)),
		  clientId_(std::move(clientId)), bankId_(std::move(bankId)),
		  balance_(balance), 
		  blocked_(blocked), closed_(closed)
	{}
	//Business ctor
	Account(std::string clientId,
		std::string bankId)
		: Account(MYUUID::generate(), std::move(clientId), std::move(bankId), 0.0, false, false) {}

	void Deposit(double amount) {
		if (closed_) throw std::runtime_error("Account closed");
		if (blocked_) throw std::runtime_error("Account blocked");
		if (amount <= 0)
			throw std::runtime_error("Invalid deposit amount");
		balance_ += amount;
	}
	void withdraw(double amount) {
		if (closed_) throw std::runtime_error("Account closed");
		if (blocked_) throw std::runtime_error("Account blocked");
		if (amount <= 0) throw std::runtime_error("Invalid amount");
		if (balance_ < amount) throw std::runtime_error("Not enough money on account");
		balance_ -= amount;
	}
	void block() noexcept { blocked_ = true; }
	void unblock() noexcept { blocked_ = false; }
	void close() noexcept { closed_ = true; }

	const std::string& getId() const noexcept { return id_; }
	const std::string& getClientId() const noexcept { return clientId_; }
	const std::string& getBankId() const noexcept { return bankId_; }
	double getBalance() const noexcept { return balance_; }
	bool isBlocked() const noexcept { return blocked_; }
	bool isClosed() const noexcept { return closed_; }
private:
	std::string id_;
	std::string clientId_;
	std::string bankId_;
	double balance_;
	bool blocked_;
	bool closed_;
};