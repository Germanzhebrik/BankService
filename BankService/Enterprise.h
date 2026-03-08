#pragma once
#include <utility>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include "UUID.h"

class Enterprise {
public:
	Enterprise(std::string id,
		std::string name,
		 std::vector<std::string> employeeIds)
		: id_(std::move(id)),
		name_(std::move(name)),
		employeeIds_(std::move(employeeIds)) {}
	Enterprise(std::string name)
		: Enterprise(MYUUID::generate(), std::move(name), {}) {}

	void addEmployee(const std::string& id) {
		employeeIds_.push_back(id);
	}
	void addEmployee(std::string&& id) {
		employeeIds_.push_back(std::move(id));
	}
	void deleteEmployee(const std::string& id) {
		if (employeeIds_.empty()) 
			throw std::runtime_error("Cant delete employee from empty enterprise");
		auto it = std::find(std::begin(employeeIds_), std::end(employeeIds_), id);
		if (it == employeeIds_.end())
			throw std::runtime_error("No such employee to delete on enterprise");
		employeeIds_.erase(it);
	}
	const std::string& getId() const noexcept { return id_; }
	const std::string& getName() const noexcept { return name_; }
	const std::vector<std::string>& getEmployeeIds() const noexcept{ return employeeIds_; }
private:
	std::string id_;
	std::string name_;
	std::vector<std::string> employeeIds_;
};