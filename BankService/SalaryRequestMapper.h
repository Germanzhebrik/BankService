#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "SalaryRequest.h"
#include "EnumUtils.h"

class SalaryRequestMapper {
public:
	static nlohmann::json toJson(const SalaryRequest& req) {
		return nlohmann::json{
			{"id", req.getId() },
			{"clientId", req.getClientId()},
			{"enterpriseId", req.getEnterpriseId()},
			{"amount", req.getAmount()},
			{"status", SalaryRequestStatusUtils::salaryRequestStatusToString(req.getStatus())}
		};
	}

	static std::unique_ptr<SalaryRequest> fromJson(const nlohmann::json& j) {
		try {
			return std::make_unique<SalaryRequest>(
				j.at("id").get<std::string>(),
				j.at("clientId").get<std::string>(),
				j.at("enterpriseId").get<std::string>(),
				j.at("amount").get<double>(),
				SalaryRequestStatusUtils::stringToSalaryRequestStatus(j.at("status"))
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("SalaryRequest JSON parsing error: " + std::string(e.what()));
		}
	}
};