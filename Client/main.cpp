#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <vector>
#include <fstream>
#include "JSONWork.h"
#include <thread>
#include <chrono>
#pragma comment(lib, "ws2_32.lib")

int main()
{
	/*Инициализация сокетных интерфейсов WinAPI32*/
	//Определение версии сокетов
	WSADATA wsData;

	//Запуск программного интерфейса сокетов в WIN32API
	int erStat = WSAStartup(MAKEWORD(2, 2), &wsData); // 2 << 8 || 2

	//Теперь проверка на ошибки в открытии сокетов
	if (erStat != 0) {
		std::cout << "Error WinSock version initialization#";
		std::cout << WSAGetLastError();
		return 1;
	}
	else std::cout << "WinSock initializatio is OK" << std::endl;

	/*Создание сокета и инициализация*/
	SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0); // Создание сокета, params(семейство адресов(в моем случае IPv4), тип сокета(у мена TCP), тип протокола)
	if (clientSocket == INVALID_SOCKET) {
		std::cout << "Error initialization socket #";
		std::cout << WSAGetLastError();
		WSACleanup();
		return 1;
	}
	else std::cout << "Server initialization socket is OK" << std::endl;

	/*Оргнизация подключения к серверу*/
	in_addr ip_to_num;
	erStat = inet_pton(AF_INET, "127.0.0.1", &ip_to_num);
	if (erStat <= 0) {
		std::cout << "Error IP translation to special numeric format" << std::endl;
		return 1;
	}

	sockaddr_in servInfo;
	servInfo.sin_family = AF_INET;
	servInfo.sin_addr = ip_to_num;
	servInfo.sin_port = htons(5000);

	erStat = connect(clientSocket, (sockaddr*)&servInfo, sizeof(servInfo));
	if (erStat != 0) {
		std::cout << "Connection to server is FAILED. Error #" << WSAGetLastError();
		closesocket(clientSocket);
		WSACleanup();
		return 1;
	}
	else std::cout << "Connection to server is OK. Ready to send a message to Server" << std::endl;

	while (true) {
		std::cout << "working with server" << std::endl;
		std::this_thread::sleep_for(std::chrono::seconds(10));
	}
	
	
	closesocket(clientSocket);
	WSACleanup();
	return 0;
}



//-------------------------Example of JSON transport------------------------
/*std::ifstream file("test.json");
	json clientJson;
	file >> clientJson;

	if (!SendJSON(clientSocket, clientJson)) {
		std::cout << "Error send message to server!" << std::endl;
	}

	json serverJson;
	if (!RecvJSON(clientSocket, serverJson)) {
		std::cout << "Error receive message from server" << std::endl;
	}
	std::cout << serverJson.dump(4);*/



//-------------------------Example of string transport----------------------
/*const int BUFF_SIZE = 1024;
	std::vector<char> clientBuff(BUFF_SIZE), servBuff(BUFF_SIZE);
	int packetSize = 0;*/
	/*while (true) {
		std::cout << "Your message to server : ";
		fgets(clientBuff.data(), clientBuff.size(), stdin);


		if (clientBuff[0] == 'x' && clientBuff[1] == 'x' && clientBuff[2] == 'x') {
			std::cout << "Client stop hosting";
			shutdown(clientSocket, SB_BOTH);
			closesocket(clientSocket);
			WSACleanup();
			return 0;
		}
		packetSize = send(clientSocket, clientBuff.data(), clientBuff.size(), 0);
		if (packetSize == SOCKET_ERROR) {
			std::cout << "Error send message to server";
			closesocket(clientSocket);
			WSACleanup();
			return 1;
		}


		std::cout << "Message from server : ";
		packetSize = recv(clientSocket, servBuff.data(), servBuff.size(), 0);
		if (packetSize == SOCKET_ERROR) {
			std::cout << "Error receive massage from server";
			closesocket(clientSocket);
			WSACleanup();
			return 1;
		}
		else std::cout << "Server message: " << servBuff.data() << std::endl;

	}*/