#pragma once
#include "UUID.h"

enum SalaryRequestStatus {
	PENDING,
	APPROVED,
	REJECTED
};

class SalaryRequest {
public:
	SalaryRequest(const std::string& clientId,
		const std::string& enterpriseId)
		: id_(UUID::generate()),
		  clientId_(clientId), enterpriseId_(enterpriseId), 
		  status_(SalaryRequestStatus::PENDING)
	{}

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