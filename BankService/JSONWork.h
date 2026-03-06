#pragma once
#include <nlohmann/json.hpp>
#include <WinSock2.h>
#include <ws2tcpip.h>

using json = nlohmann::json;

bool SendJSON(SOCKET s, const json& j) {
	std::string j_string = j.dump().c_str();
	int bytesSend = send(s, j_string.c_str(), j_string.length(), 0);
	return bytesSend != SOCKET_ERROR;
}

bool RecvJSON(SOCKET s, json& j) {
	int buff_size = 1024;
	std::vector<char> serverBuff(buff_size);

	int receiveBytes = recv(s, serverBuff.data(), buff_size, 0);
	if (receiveBytes <= 0) return false;

	try {
		j = json::parse(serverBuff.data(), serverBuff.data() + receiveBytes);
		return true;
	}
	catch (const json::parse_error&) {
		return false;
	}
}