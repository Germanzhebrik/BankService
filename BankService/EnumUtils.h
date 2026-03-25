#pragma once
#include <string>
#include "User.h"
#include "SalaryRequest.h"
#include "Transaction.h"

namespace RoleUtils {

	inline Role stringToRole(const std::string& str) {
		if (str == "CLIENT") return Role::CLIENT;
		if (str == "MANAGER") return Role::MANAGER;
		if (str == "ADMIN") return Role::ADMIN;
		throw std::runtime_error("Error in stringToRole");
	}

	inline std::string roleToString(Role role) {
		switch (role)
		{
		case CLIENT: return "CLIENT";
		case MANAGER: return "MANAGER";
		case ADMIN: return "ADMIN";
		}
		return "UNKNOWN";
	}
};

namespace SalaryRequestStatusUtils {

	inline SalaryRequestStatus stringToSalaryRequestStatus(const std::string& str) {
		if (str == "PENDING") return SalaryRequestStatus::PENDING;
		if (str == "APPROVED") return SalaryRequestStatus::APPROVED;
		if (str == "REJECTED") return SalaryRequestStatus::REJECTED;
		if (str == "PAID") return SalaryRequestStatus::PAID;
		throw std::runtime_error("Error in stringToSalaryRequestStatus");
	}

	inline std::string salaryRequestStatusToString(SalaryRequestStatus status) {
		switch (status)
		{
		case PENDING: return "PENDING";
		case APPROVED: return "APPROVED";
		case REJECTED: return "REJECTED";
		case PAID: return "PAID";
		}
		return "UNKNOWN";
	}

};

namespace TransactionTypeUtils {

	inline TransactionType stringToTransactionType(const std::string& str) {
		if (str == "DEPOSIT_ACCUMULATION") return TransactionType::DEPOSIT_ACCUMULATION;
		if (str == "SALARY") return TransactionType::SALARY;
		if (str == "TRANSFER") return TransactionType::TRANSFER;
		throw std::runtime_error("Error in stringToTransactionType");
	}

	inline std::string transactionTypeToString(TransactionType type) {
		switch (type)
		{
		case DEPOSIT_ACCUMULATION: return "DEPOSIT_ACCUMULATION";
		case SALARY: return "SALARY";
		case TRANSFER: return "TRANSFER";
		}
		return "UNKNOWN";
	}

};
//test