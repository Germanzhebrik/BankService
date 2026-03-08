#include "Server.h"

Server::Server(std::string ipAddress, int port, std::shared_ptr<StorageContext> storage)
	: ipAddress_(std::move(ipAddress)), port_(port), storage_(storage),
	  serverSocket_(INVALID_SOCKET), isRunning_(false)
{
	initWinSock();
	setupSocket();
}

Server::~Server() {
	stop();
	WSACleanup();
}

void Server::initWinSock() {
	WSAData wsData;
	if (WSAStartup(MAKEWORD(2, 2), &wsData) != 0)
		throw std::runtime_error("Error WinSock initialization# " + std::to_string(WSAGetLastError()));
	std::cout << "WinSock initialization is OK" << std::endl;
}

void Server::setupSocket() {
	serverSocket_ = socket(AF_INET, SOCK_STREAM, 0);
	if (serverSocket_ == INVALID_SOCKET) 
		throw std::runtime_error("Error socket initialization: " + std::to_string(WSAGetLastError()));

	in_addr ip_to_num;
	if (inet_pton(AF_INET, ipAddress_.c_str(), &ip_to_num) <= 0) 
		throw std::runtime_error("Error IP translation to special numeric format");

	sockaddr_in servInfo;
	ZeroMemory(&servInfo, sizeof(servInfo));
	servInfo.sin_family = AF_INET;
	servInfo.sin_addr = ip_to_num;
	servInfo.sin_port = htons(port_);

	if (bind(serverSocket_, (sockaddr*)&servInfo, sizeof(servInfo)) != 0)
		throw std::runtime_error("Error Socket binding: " + std::to_string(WSAGetLastError()));
	std::cout << "Socket binding to server is OK" << std::endl;
}

void Server::start() {
	if (listen(serverSocket_, SOMAXCONN) != 0)
		throw std::runtime_error("Can't start listening. Error: " + std::to_string(WSAGetLastError()));
	
	std::cout << "Server is listening..." << std::endl;
	isRunning_ = true;

	sockaddr_in clientInfo;
	ZeroMemory(&clientInfo, sizeof(clientInfo));
	int clientInfoSize = sizeof(clientInfo);

	while (isRunning_) {
		SOCKET clientConn = accept(serverSocket_, (sockaddr*)&clientConn, &clientInfoSize);

		if (clientConn == INVALID_SOCKET) {
			if (!isRunning_) break;
			std::cerr << "Error with connection to client socket #" << WSAGetLastError() << std::endl;
			continue;
		}
		std::cout << "Client connected successfully" << std::endl;

		std::thread(&Server::handleClient, clientConn, storage_).detach();
	}
}

void Server::stop() {
	isRunning_ = false;
	if (serverSocket_ != INVALID_SOCKET) {
		closesocket(serverSocket_);
		serverSocket_ = INVALID_SOCKET;
	}
}

void Server::handleClient(SOCKET clientSocket, std::shared_ptr<StorageContext> storage) {
	char buffer[4096];
	try {
		while (true) {
			int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

			if (bytesReceived > 0) {
				buffer[bytesReceived] = '\0';
				std::string clientMessage(buffer);
				// message proccessing, given json's to services
			}
			else if (bytesReceived == 0) {
				std::cout << "Client gracefully disconnected" << std::endl;
				break;
			}
			else {
				int error = WSAGetLastError();
				std::cerr << "Client disconnected abruptly or recv failed. Error: " << error << std::endl;
				break;
			}
		}
	}
	catch (const std::exception& e) {
		std::cerr << "Exception in client handler: " << e.what() << std::endl;
	}
	closesocket(clientSocket);
	std::cout << "Client socket closed. Thread ending." << std::endl;
}