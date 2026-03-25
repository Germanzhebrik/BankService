#include "NetworkClient.h"

NetworkClient::NetworkClient(std::string ipAddress, int port)
	: ipAddress_(std::move(ipAddress)), port_(port), clientSocket_(INVALID_SOCKET), isConnected_(false)
{
	initWinSock();
}

NetworkClient::~NetworkClient() 
{
	disconnect();
	WSACleanup();
}

void NetworkClient::initWinSock() {
    WSADATA wsData;
    if (WSAStartup(MAKEWORD(2, 2), &wsData) != 0) {
        throw std::runtime_error("WinSock initialization failed: " + std::to_string(WSAGetLastError()));
    }
}

void NetworkClient::connectToServer() {
    clientSocket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket_ == INVALID_SOCKET) {
        throw std::runtime_error("Socket creation failed: " + std::to_string(WSAGetLastError()));
    }

    in_addr ip_to_num;
    if (inet_pton(AF_INET, ipAddress_.c_str(), &ip_to_num) <= 0) {
        throw std::runtime_error("Invalid IP address format.");
    }

    sockaddr_in servInfo;
    ZeroMemory(&servInfo, sizeof(servInfo));
    servInfo.sin_family = AF_INET;
    servInfo.sin_addr = ip_to_num;
    servInfo.sin_port = htons(port_);

    if (connect(clientSocket_, (sockaddr*)&servInfo, sizeof(servInfo)) != 0) {
        closesocket(clientSocket_);
        clientSocket_ = INVALID_SOCKET;
        throw std::runtime_error("Connection to server failed: " + std::to_string(WSAGetLastError()));
    }

    isConnected_ = true;
    std::cout << "[Network] Successfully connected to server " << ipAddress_ << ":" << port_ << std::endl;
}

void NetworkClient::disconnect() {
    if (clientSocket_ != INVALID_SOCKET) {
        closesocket(clientSocket_);
        clientSocket_ = INVALID_SOCKET;
        isConnected_ = false;
        std::cout << "[Network] Disconnected from server." << std::endl;
    }
}

std::string NetworkClient::sendRequest(const std::string& requestJson) {
    if (!isConnected_)
        throw std::runtime_error("Cannot send request: Not connected to server.");

    int bytesSend = send(clientSocket_, requestJson.c_str(), requestJson.length(), 0);

    if (bytesSend == SOCKET_ERROR)
        throw std::runtime_error("Failed to send data: " + std::to_string(WSAGetLastError()));

    char buffer[65536];
    int bytesReceived = recv(clientSocket_, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        return std::string(buffer);
    }
    else if (bytesReceived == 0) {
        throw std::runtime_error("Server closed the connection");
    }
    else {
        throw std::runtime_error("Error receiving data: " + std::to_string(WSAGetLastError()));
    }
}

nlohmann::json NetworkClient::sendRequest(const nlohmann::json& requestJson) {
    std::string rawResponse = sendRequest(requestJson.dump());
    return nlohmann::json::parse(rawResponse);
}