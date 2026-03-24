#pragma once
#include "StorageContext.h"
#include <iostream>

class DatabaseSeeder {
public:
	static void seed(StorageContext& storage) {
		if (storage.getBanks().findAll().empty()) {
			std::cout << "[Seeding] Adding default banks..." << std::endl;
			storage.getBanks().save(Bank("Alpha bank", 0.1));
			storage.getBanks().save(Bank("Tinkoff bank", 0.16));
			storage.getBanks().save(Bank("Belarusbank", 0.13));
			storage.getBanks().save(Bank("Sberbank", 0.11));
			storage.getBanks().save(Bank("Belinvestbank", 0.09));
		}
		if (storage.getEnterprises().findAll().empty()) {
			std::cout << "[Seeding] Adding default enterprises..." << std::endl;
			storage.getEnterprises().save(Enterprise("Yandex", 1000.0));
			storage.getEnterprises().save(Enterprise("Innowise", 560.0));
			storage.getEnterprises().save(Enterprise("Modsen", 740.0));
			storage.getEnterprises().save(Enterprise("SoftTeco", 870.0));
			storage.getEnterprises().save(Enterprise("EPAM", 1230.0));
		}
	}
};