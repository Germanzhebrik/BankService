#pragma once
#include <utility>
#include <ctime>
#include "UUID.h"

class LogEntry {
public:
	LogEntry(std::string id,
		std::string userId,
		std::string action,
		std::time_t timestamp)
		: id_(std::move(id)),
		  userId_(std::move(userId)), action_(std::move(action)),
		timestamp_(std::move(timestamp))
	{}
	LogEntry(std::string userId,
		std::string action)
		: LogEntry(UUID::generate(), std::move(userId), std::move(action), std::time_t(nullptr)) {}

	const std::string& getId() const noexcept { return id_; }
	const std::string& getUserId() const noexcept{ return userId_; }
	const std::string& getAction() const noexcept { return action_; }
	std::time_t getTimestamp() const noexcept { return timestamp_; }
private:
	std::string id_;
	std::string userId_;
	std::string action_;
	std::time_t timestamp_;
};