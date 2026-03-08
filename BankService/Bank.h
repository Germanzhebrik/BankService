#pragma once
#include <utility>
#include "UUID.h"

class Bank {
public:
	Bank(std::string id,
		std::string name)
		: id_(std::move(id)), name_(std::move(name)) {}
	Bank(std::string name)
		: Bank(MYUUID::generate(), std::move(name)) {}

	const std::string& getId() const { return id_; }
	const std::string& getName() const { return name_; }
private:
	std::string id_;
	std::string name_;
};