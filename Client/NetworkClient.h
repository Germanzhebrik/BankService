#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif 

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif // !WIN32_LEAN_AND_MEAN

#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <nlohmann/json.hpp>
#include <stdio.h>
#include <vector>
#include <fstream>
#include <thread>
#include <chrono>
#include <stdexcept>

#pragma comment(lib, "ws2_32.lib")

class NetworkClient {
private:
	std::string ipAddress_;
	int port_;
	SOCKET clientSocket_;
	bool isConnected_;

	void initWinSock();
public:
	NetworkClient(std::string ipAddress, int port);
	~NetworkClient();

	void connectToServer();
	void disconnect();

	std::string sendRequest(const std::string& requestJson);

	nlohmann::json sendRequest(const nlohmann::json& requestJson);
	bool isConnected() const noexcept { return isConnected_; }
};