#pragma once
#include "UUID.h"
#include <stdexcept>

class Account {
public:
	Account(const std::string& clientId,
		const std::string& bankId)
		: id_(UUID::generate()),
		  clientId_(clientId), bankId_(bankId),
		  balance_(0.0), 
		  blocked_(false), closed_(false)
	{}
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

	double getBalance() const noexcept { return balance_; }
	std::string getClientId() const noexcept { return clientId_; }
	std::string getId() const noexcept { return id_; }
private:
	std::string id_;
	std::string clientId_;
	std::string bankId_;
	double balance_;
	bool blocked_;
	bool closed_;
};