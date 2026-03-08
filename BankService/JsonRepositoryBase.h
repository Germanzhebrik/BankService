#pragma once
#include <fstream>
#include <shared_mutex>
#include <vector>
#include <memory>
#include <algorithm>
#include <string>
#include <stdexcept>
#include <utility>
#include <nlohmann/json.hpp>
#include "IBaseInterface.h"

using json = nlohmann::json;

// virtual public - to solve the problem of rhomboid inheritance
template <typename T, typename Mapper>
class JsonRepositoryBase : virtual public IBaseInterface<T> {
protected:
	std::string filePath_;
	std::vector<std::unique_ptr<T>> data_;
	mutable std::shared_mutex mutex_;

	void load() {
		std::unique_lock lock(mutex_);
		std::ifstream file(filePath_);
		
		// If the file does not exist, creating new file(first running)
		if (!file.is_open()) {
			data_.clear();
			return;
		}
		//if file empty or corrupted => error
		if (file.peek() == std::ifstream::traits_type::eof())
			throw std::runtime_error("Database file is empty or corrupted: " + filePath_);

		try {
			nlohmann::json j;
			file >> j;
			data_.clear();
			for (const auto& item : j)
				data_.push_back(Mapper::fromJson(item));
		}
		catch (const std::exception& e) {
			throw std::runtime_error("Error to parse JSON from: " + filePath_ + " :" + e.what());
		}
	}

	//Can be called only from mutex_lock method
	void saveToFile() const{
		nlohmann::json j = nlohmann::json::array();
		for (const auto& item : data_)
			j.push_back(Mapper::toJson(*item));

		std::ofstream file(filePath_);
		file << j.dump(4);
	}

	std::unique_ptr<T> clone(const T& obj) const {
		return Mapper::fromJson(Mapper::toJson(obj));
	}
public:
	explicit JsonRepositoryBase(std::string fileName)
		: filePath_(std::move(fileName)), data_() 
	{
		load();
	}
	void save(const T& obj) override {
		std::unique_lock lock(mutex_);

		auto it = std::find_if(data_.begin(), data_.end(),
			[&obj](const auto& item) {
				return item->getId() == obj.getId();
			});
		if (it != data_.end())
			*it = clone(obj);
		else
			data_.push_back(clone(obj));
		saveToFile();
	}
	// return nullptr, if elem with such id doesn't exist
	std::unique_ptr<T> findById(const std::string& id) const override {
		std::shared_lock lock(mutex_);
		auto it = std::find_if(data_.begin(), data_.end(), [&id](const auto& item) {
			return item->getId() == id;
		});
		return (it != data_.end()) ? clone(**it) : nullptr;
	}

	std::vector<std::unique_ptr<T>> findAll() const override {
		std::shared_lock lock(mutex_);
		std::vector<std::unique_ptr<T>> result;
		for (const auto& item : data_) {
			result.push_back(clone(*item));
		}
		return result;
	}
	// true - correct removing, false - no such element 
	bool remove(const std::string& id) override {
		std::unique_lock lock(mutex_);
		auto it = std::remove_if(data_.begin(), data_.end(), [&id](const auto& item) {
			return item->getId() == id;
		});
		if (it != data_.end()) {
			data_.erase(it, data_.end());
			saveToFile();
			return true;
		}
		return false;
	}

};
