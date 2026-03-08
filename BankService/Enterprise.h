#pragma once
#include "UUID.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

class Enterprise {
public:
	Enterprise(const std::string& id,
		const std::string& name,
		const std::vector<std::string>& employeeIds)
		: id_(id),
		name_(name),
		employeeIds_(employeeIds) {}
	Enterprise(const std::string& name)
		: Enterprise(UUID::generate(), name, {}) {}

	void addEmployee(const std::string& id) {
		employeeIds_.push_back(id);
	}
	void deleteEmployee(const std::string& id) {
		if (employeeIds_.empty()) 
			throw std::runtime_error("Cant delete employee from empty enterprise");
		auto it = std::find(std::begin(employeeIds_), std::end(employeeIds_), id);
		if (it == employeeIds_.end())
			throw std::runtime_error("No such employee to delete on enterprise");
		employeeIds_.erase(it);
	}
	std::string getId() const noexcept { return id_; }
	std::string getName() const noexcept { return name_; }
private:
	std::string id_;
	std::string name_;
	std::vector<std::string> employeeIds_;
};