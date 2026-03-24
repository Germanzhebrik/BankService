#pragma once
#include <utility>
#include "UUID.h"

enum SalaryRequestStatus {
	PENDING,
	APPROVED,
	REJECTED,
	PAID
};

class SalaryRequest {
public:
	SalaryRequest(std::string id,
		std::string clientId,
		std::string enterpriseId,
		double amount,
		SalaryRequestStatus status)
		: id_(std::move(id)),
		  clientId_(std::move(clientId)), enterpriseId_(std::move(enterpriseId)),
		  amount_(amount), status_(status)
	{}
	SalaryRequest(std::string clientId,
		std::string enterpriseId, double amount)
		: SalaryRequest(MYUUID::generate(), std::move(clientId), std::move(enterpriseId), amount ,SalaryRequestStatus::PENDING) {}

	void approve() noexcept { status_ = SalaryRequestStatus::APPROVED; }
	void reject() noexcept { status_ = SalaryRequestStatus::REJECTED; }

	const std::string& getId() const noexcept { return id_; }
	const std::string& getClientId() const noexcept { return clientId_; }
	const std::string& getEnterpriseId() const noexcept { return enterpriseId_; }
	double getAmount() const noexcept { return amount_; }
	SalaryRequestStatus getStatus() const noexcept { return status_; }

	void setStatus(SalaryRequestStatus status) noexcept { status_ = status; }
private:
	std::string id_;
	std::string clientId_;
	std::string enterpriseId_;
	double amount_;
	SalaryRequestStatus status_;
};