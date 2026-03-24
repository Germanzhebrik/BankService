#pragma once
#include <thread>
#include <iostream>
#include <chrono>
#include "BankingService.h"

class BankBackgroundWorker {
private:
	BankingService& banking_;
	StorageContext& storage_;
	bool isRunning_ = false;
	std::thread workerThread_;
public:
	explicit BankBackgroundWorker(BankingService& banking, StorageContext& storage) : banking_(banking), storage_(storage) {}

	void start() {
		isRunning_ = true;
		workerThread_ = std::thread([this]() {
			while (isRunning_) {
				std::this_thread::sleep_for(std::chrono::minutes(1));
				if (!isRunning_) break;

				try {
					banking_.proccessInterests();
				}
				catch (const std::exception& e) {
					std::cerr << "Critical: Interest thread error: " << e.what() << std::endl;
					try {
						storage_.getLogs().save(LogEntry("SYSTEM", "ERROR in Interest Process: " + std::string(e.what())));
					}
					catch (...) {}
				}
			}
		});
	}
	void stop() {
		isRunning_ = false;
		if (workerThread_.joinable()) workerThread_.join();
	}
	~BankBackgroundWorker() {
		stop();
	}
};