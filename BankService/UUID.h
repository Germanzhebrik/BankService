#pragma once
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

using uuid = boost::uuids::uuid;

class MYUUID 
{
public:
	MYUUID() : _u(boost::uuids::random_generator()()) {}
	MYUUID(const uuid& u) : _u(u) {}
	static std::string generate() {
		boost::uuids::random_generator gen;
		boost::uuids::uuid u = gen();
		return boost::uuids::to_string(u);
	}
private:
	uuid _u;
};