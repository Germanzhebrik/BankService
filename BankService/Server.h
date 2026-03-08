#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "StorageContext.h"
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <stdio.h>
#pragma comment(lib, "ws2_32.lib")

class Server {
private:
	std::string ipAddress_;
	int port_;
	SOCKET serverSocket_;
	std::shared_ptr<StorageContext> storage_;
	bool isRunning_;

	void initWinSock();
	void setupSocket();

	static void handleClient(SOCKET clientSocket, std::shared_ptr<StorageContext> storage);
public:
	Server(std::string ip, int port, std::shared_ptr<StorageContext>);
	~Server();

	void start();
	void stop();
};