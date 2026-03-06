#pragma once
#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <nlohmann/json.hpp>

struct User {
	std::string id;
	std::string user_name;
	std::string password_hash;
	std::string role;
	bool approved = false;
};

struct Bank {
	std::string ID;
	std::string name;
};

struct Account {

};


class JsonDb {
public:

private:

};