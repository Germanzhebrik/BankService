#pragma once
#include <utility>
#include <stdexcept>
#include "UUID.h"

class Deposit {
public:
	Deposit(std::string id,
			std::string clientId,
			std::string bankId,
			double balance, double interestRate,
			bool blocked, bool closed)
		: id_(std::move(id)), clientId_(std::move(clientId)), bankId_(bankId),
		  balance_(balance), interestRate_(interestRate),
		  blocked_(blocked), closed_(closed) {}
	Deposit(std::string clientId, std::string bankId, double interestRate, double initialAmount = 0)
		: Deposit(MYUUID::generate(), std::move(clientId), std::move(bankId), initialAmount, interestRate, false, false) {}

	void deposit(double amount) {
		if (closed_) throw std::runtime_error("Deposit close");
		if (blocked_) throw std::runtime_error("Deposit block");
		if (amount <= 0) throw std::runtime_error("Invalid amount");
		balance_ += amount;
	}
	void accumulate() {
		balance_ += balance_ * interestRate_;
	}
	void withdraw(double amount) {
		if (closed_) throw std::runtime_error("Deposit close");
		if (blocked_) throw std::runtime_error("Deposit block");
		if (amount <= 0) throw std::runtime_error("Invalid amount");
		if (balance_ < amount) throw std::runtime_error("Not enough money on deposit");
		balance_ -= amount;
	}

	void block() noexcept { blocked_ = true; }
	void unblock() noexcept { blocked_ = false; }
	void close() noexcept { closed_ = true; }

	const std::string& getId() const noexcept { return id_; }
	const std::string& getClientId() const noexcept { return clientId_; }
	const std::string& getBankId() const noexcept { return bankId_; }
	double getBalance() const noexcept { return balance_; }
	double getInterestRate() const noexcept { return interestRate_;  }
	bool isBlocked() const noexcept { return blocked_; }
	bool isClosed() const noexcept { return closed_; }
private:
	std::string id_;
	std::string clientId_;
	std::string bankId_;
	double balance_;
	double interestRate_;
	bool blocked_;
	bool closed_;
};