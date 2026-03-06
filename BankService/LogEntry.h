#pragma once
#include "UUID.h"
#include <ctime>

class LogEntry {
public:
	LogEntry(const std::string& userId,
		const std::string& action)
		: id_(UUID::generate()),
		  userId_(userId), action_(action),
		timestamp_(std::time_t(nullptr))
	{}
	std::string getId() const noexcept { return id_; }

private:
	std::string id_;
	std::string userId_;
	std::string action_;
	std::time_t timestamp_;
};