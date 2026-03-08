#pragma once
#include "UUID.h"

class Bank {
public:
	Bank(const std::string& id,
		const std::string& name)
		: id_(id), name_(name) {}
	Bank(const std::string& name)
		: Bank(UUID::generate(), name) {}

	std::string GetId() const { return id_; }
	std::string GetName() const { return name_; }
private:
	std::string id_;
	std::string name_;
};