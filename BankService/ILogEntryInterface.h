#pragma once
#include "IBaseInterface.h"
#include "LogEntry.h"

class ILogEntryInterface : virtual public IBaseInterface<LogEntry>{
public:
	virtual std::vector<std::unique_ptr<LogEntry>> findUserLogs(const std::string& userId) const = 0;
};