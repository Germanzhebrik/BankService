#pragma once
#include "ILogEntryInterface.h"
#include "JsonRepositoryBase.h"
#include "LogEntryMapper.h"

class JsonLogEntryRepository : public JsonRepositoryBase<LogEntry, LogEntryMapper>, public ILogEntryInterface {
public:
	explicit JsonLogEntryRepository(std::string dbDir)
		: JsonRepositoryBase(std::move(dbDir) + "/logs.json") {
	}

	std::vector<std::unique_ptr<LogEntry>> findUserLogs(const std::string& userId) const {
		std::shared_lock lock(this->mutex_);
		std::vector<std::unique_ptr<LogEntry>> result;

		for (const auto& item : this->data_)
			if (item->getUserId() == userId)
				result.push_back(clone(*item));
		return result;
	}
};
