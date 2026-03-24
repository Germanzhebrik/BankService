#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif 

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif 


#include <string>
#include <iostream>
#include <memory>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <stdio.h>
#include "StorageContext.h"
#include "AdminService.h"
#include "AuthService.h"
#include "BankingService.h"
#include "ClientService.h"
#include "ManagerService.h"
#include "InterestBackgroundWorker.h"
#include "RequestController.h"

#pragma comment(lib, "ws2_32.lib")

class Server {
private:
	std::string ipAddress_;
	int port_;
	SOCKET serverSocket_;
	std::shared_ptr<StorageContext> storage_;
	bool isRunning_;

	std::unique_ptr<AdminService> adminService_;
	std::unique_ptr<AuthService> authService_;
	std::unique_ptr<BankingService> bankingService_;
	std::unique_ptr<ClientService> clientService_;
	std::unique_ptr<ManagerService> managerService_;

	std::unique_ptr<BankBackgroundWorker> backgroundWorker_;
	std::unique_ptr<RequestController> requestController_;

	void initWinSock();
	void setupSocket();

	void handleUser(SOCKET clientSocket);
public:
	Server(std::string ip, int port, std::shared_ptr<StorageContext>);
	~Server();

	void start();
	void stop();
};