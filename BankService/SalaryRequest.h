#pragma once
#include "UUID.h"

enum SalaryRequestStatus {
	PENDING,
	APPROVED,
	REJECTED
};

class SalaryRequest {
public:
	SalaryRequest(const std::string& id,
		const std::string& clientId,
		const std::string& enterpriseId,
		SalaryRequestStatus status)
		: id_(id),
		  clientId_(clientId), enterpriseId_(enterpriseId), 
		  status_(status)
	{}
	SalaryRequest(const std::string& clientId,
		const std::string& enterpriseId)
		: SalaryRequest(UUID::generate(), clientId, enterpriseId, SalaryRequestStatus::PENDING) {}

	void approve() noexcept { status_ = SalaryRequestStatus::APPROVED; }
	void reject() noexcept { status_ = SalaryRequestStatus::REJECTED; }

	std::string getId() const noexcept { return id_; }
	SalaryRequestStatus getStatus() const noexcept { return status_; }
private:
	std::string id_;
	std::string clientId_;
	std::string enterpriseId_;
	SalaryRequestStatus status_;

};