#pragma once
#include "IBaseInterface.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

template <typename T>
class JsonRepository {
protected:
	std::string filePath;

	std::vector<T> load() const{

	}
};