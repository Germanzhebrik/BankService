#include <iostream>
#include "Server.h"
#include "StorageContext.h"
#include "DatabaseSeeder.h"

int main()
{
	// Dont forget to start interests proccessing!!!
	try {
		std::string dbPath = "data/json";
		auto storage = std::make_shared<StorageContext>(dbPath);

		DatabaseSeeder::seed(*storage);

		Server myServer("127.0.0.1", 5000, storage);

		myServer.start();

	}
	catch (const std::exception& e) {
		std::cout << "Server fatal error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}
