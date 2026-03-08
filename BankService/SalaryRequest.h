#pragma once
#include <utility>
#include "UUID.h"

enum SalaryRequestStatus {
	PENDING,
	APPROVED,
	REJECTED
};

class SalaryRequest {
public:
	SalaryRequest(std::string id,
		std::string clientId,
		std::string enterpriseId,
		SalaryRequestStatus status)
		: id_(std::move(id)),
		  clientId_(std::move(clientId)), enterpriseId_(std::move(enterpriseId)),
		  status_(status)
	{}
	SalaryRequest(std::string clientId,
		std::string enterpriseId)
		: SalaryRequest(MYUUID::generate(), std::move(clientId), std::move(enterpriseId), SalaryRequestStatus::PENDING) {}

	void approve() noexcept { status_ = SalaryRequestStatus::APPROVED; }
	void reject() noexcept { status_ = SalaryRequestStatus::REJECTED; }

	const std::string& getId() const noexcept { return id_; }
	const std::string& getClientId() const noexcept { return clientId_; }
	const std::string& getEnterpriseId() const noexcept { return enterpriseId_; }
	SalaryRequestStatus getStatus() const noexcept { return status_; }
private:
	std::string id_;
	std::string clientId_;
	std::string enterpriseId_;
	SalaryRequestStatus status_;

};