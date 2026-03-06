#pragma once
#include "UUID.h"
#include <stdexcept>

class Deposit {
public:
	Deposit(std::string clientId, double interestRate)
		: id_(UUID::generate()), clientId_(clientId),
		balance_(0.0), interestRate_(interestRate),
		blocked_(false), closed_(false)
	{
	}
	void deposit(double amount) {
		if (closed_) throw std::runtime_error("Deposit close");
		if (blocked_) throw std::runtime_error("Deposit block");
		if (amount <= 0) throw ("Invalid amount");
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

	std::string getClientId() const noexcept { return clientId_; }
	std::string getId() const noexcept { return id_; }
	double getBalance() const noexcept { return balance_; }

private:
	std::string id_;
	std::string clientId_;
	double balance_;
	double interestRate_;
	bool blocked_;
	bool closed_;
};