#pragma once
#include "IUserInterface.h"
#include "UserMapper.h"
#include "JsonRepositoryBase.h"
#include "EnumUtils.h"

class JsonUserRepository : public JsonRepositoryBase<User, UserMapper>, public IUserInterface {
public:
	explicit JsonUserRepository(std::string dbDir)
		: JsonRepositoryBase(std::move(dbDir) + "/users.json") {}

	std::vector<std::unique_ptr<User>> findByRole(Role role) const override {
		std::shared_lock lock(this->mutex_);
		std::vector<std::unique_ptr<User>> result;

		for (const auto& item : this->data_) 
			if (item->getRole() == role)
				result.push_back(clone(*item));
		return result;
	}

	std::vector<std::unique_ptr<User>> findUnapprovedClients() const override {
		std::shared_lock lock(this->mutex_);
		std::vector<std::unique_ptr<User>> result;

		for(const auto& item : this->data_)
			if (item->getRole() == Role::CLIENT) {
				const auto& client = dynamic_cast<const Client&>(*item);
				if (!client.isApproved())
					result.push_back(clone(*item));
			}
		return result;
	}

	std::unique_ptr<User> findByLogin(const std::string& login) const override {
		std::shared_lock lock(this->mutex_);

		auto it = std::find_if(this->data_.begin(), this->data_.end(), [&login](const auto& item) {
			return item->getLogin() == login;
			});
		return (it != this->data_.end()) ? clone(**it) : nullptr;
	}
};