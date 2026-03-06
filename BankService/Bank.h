#pragma once
#include "UUID.h"

class Bank {
public:
	Bank(const std::string& name)
		: id_(UUID::generate()), name_(name) {}
	std::string GetId() const { return id_; }
	std::string GetName() const { return name_; }
private:
	std::string id_;
	std::string name_;
};