#pragma once
#include <thread>
#include <iostream>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include "BankingService.h"
#include <atomic>

class BankBackgroundWorker {
private:
	BankingService& banking_;
	StorageContext& storage_;

	std::atomic<bool> isRunning_{false};

	std::thread workerThread_;
	std::condition_variable cv_;
	std::mutex cv_m_;
public:
	explicit BankBackgroundWorker(BankingService& banking, StorageContext& storage) : banking_(banking), storage_(storage) {}

	void start() {
		if (isRunning_) return;
		isRunning_ = true;

		
		workerThread_ = std::thread([this]() {
			while (isRunning_) {
				{
					std::unique_lock<std::mutex> lock(cv_m_);

					cv_.wait_for(lock, std::chrono::minutes(5), [this] {return !isRunning_.load(); });
				
				}
				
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
		if (!isRunning_) return;
		isRunning_ = false;
		cv_.notify_all();

		if (workerThread_.joinable()) workerThread_.join();
	}
	~BankBackgroundWorker() {
		stop();
	}
};