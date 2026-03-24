#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include "Enterprise.h"

class EnterpriseMapper {
public:
	static nlohmann::json toJson(const Enterprise& enterprise) {
		return nlohmann::json{
			{ "id", enterprise.getId() },
			{ "name", enterprise.getName() },
			{ "salaryAmount", enterprise.getSalaryAmount()},
			{ "employeeIds", enterprise.getEmployeeIds() }
		};
	}

	static std::unique_ptr<Enterprise> fromJson(const nlohmann::json& j) {
		try {
			return std::make_unique<Enterprise>(
				j.at("id").get<std::string>(),
				j.at("name").get<std::string>(),
				j.at("salaryAmount").get<double>(),
				j.at("employeeIds").get<std::vector<std::string>>()
			);
		}
		catch (const nlohmann::json::exception& e) {
			throw std::runtime_error("Enterprise JSON parsing error: " + std::string(e.what()));
		}
	}
};