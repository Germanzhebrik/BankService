#pragma once
#include <utility>
#include "UUID.h"

class Bank {
public:
	Bank(std::string id,
		std::string name, double defRate)
		: id_(std::move(id)), name_(std::move(name)), defaultInterestRate_(defRate) {}
	Bank(std::string name, double defRate)
		: Bank(MYUUID::generate(), std::move(name), defRate) {}

	const std::string& getId() const noexcept { return id_; }
	const std::string& getName() const noexcept { return name_; }
	const double getInterestRate() const noexcept { return defaultInterestRate_; }
private:
	std::string id_;
	std::string name_;
	double defaultInterestRate_;
};