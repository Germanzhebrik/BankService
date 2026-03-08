#pragma once
#include "UUID.h"
#include <ctime>

class LogEntry {
public:
	LogEntry(const std::string& id,
		const std::string& userId,
		const std::string& action,
		const std::time_t& timestamp)
		: id_(id),
		  userId_(userId), action_(action),
		timestamp_(timestamp)
	{}
	LogEntry(const std::string& userId,
		const std::string& action)
		: LogEntry(UUID::generate(), userId, action, std::time_t(nullptr)) {}

	std::string getId() const noexcept { return id_; }

private:
	std::string id_;
	std::string userId_;
	std::string action_;
	std::time_t timestamp_;
};