#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "LogEntry.h"

class LogEntryMapper {
public:
	static nlohmann::json toJson(const LogEntry& log) {
		return nlohmann::json{
			{"id", log.getId()},
			{"userId", log.getUserId()},
			{"action", log.getAction()},
			{"timestamp", static_cast<long long>(log.getTimestamp())}
		};
	}

	static std::unique_ptr<LogEntry> fromJson(const nlohmann::json& j) {
		try {
			return std::make_unique<LogEntry>(
				j.at("id").get<std::string>(),
				j.at("userId").get<std::string>(),
				j.at("action").get<std::string>(),
				static_cast<std::time_t>(j.at("timestamp").get<long long>())
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("LogEntry JSON parsing error: " + std::string(e.what()));
		}
	}
};