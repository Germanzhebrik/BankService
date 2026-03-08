#include <iostream>
#include "Server.h"
#include "StorageContext.h"


int main()
{
	try {
		auto storage = std::make_shared<StorageContext>("data/json");

		Server myServer("127.0.0.1", 5000, storage);

		myServer.start();
	}
	catch (const std::exception& e) {
		std::cout << "Server fatal error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}


