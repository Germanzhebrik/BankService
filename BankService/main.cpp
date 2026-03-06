#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <nlohmann/json.hpp>
#include <stdio.h>
#include <thread>
#include <vector>
#include <string>
#include "JSONWork.h"
#include <chrono>

#pragma comment(lib, "ws2_32.lib")

void clientHandle(SOCKET clientConn) {
	while (true) {
		std::cout << "Thread is working" << std::endl;		
		std::this_thread::sleep_for(std::chrono::seconds(10));
	}
}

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
	SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0); // Создание сокета, params(семейство адресов(в моем случае IPv4), тип сокета(у мена TCP), тип протокола)
	if (serverSocket == INVALID_SOCKET) {
		std::cout << "Error initialization socket #";
		std::cout << WSAGetLastError();
		WSACleanup();
		return 1;
	}
	else std::cout << "Server initialization socket is OK" << std::endl;

	/* Привзка сокета к паре IP/порт */
	// Преобразование IP адреса в формат, необходимый для bind
	in_addr ip_to_num;
	erStat = inet_pton(AF_INET, "127.0.0.1", &ip_to_num);
	if (erStat <= 0) {
		std::cout << "Error IP translation to special numeric format" << std::endl;
		return 1;
	}
	
	// инициализация переменной, которая хранит в себе инфу об IP адресе(семейство и сам адрес) и номере порта
	sockaddr_in servInfo;
	servInfo.sin_family = AF_INET;
	servInfo.sin_addr = ip_to_num;
	servInfo.sin_port = htons(5000);
	
	// привязка сокета к адресу и порту
	erStat = bind(serverSocket, (sockaddr*)&servInfo, sizeof(servInfo));
	if (erStat != 0) {
		std::cout << "Error Socket binding to server info. Error #" << WSAGetLastError() << std::endl;
		closesocket(serverSocket);
		WSACleanup();
		return 1;
	}
	else std::cout << "Socket binding to server is OK" << std::endl;

	/*Прослушивание привязанного порта для идентификации подключений*/
	erStat = listen(serverSocket, SOMAXCONN);
	if (erStat != 0) {
		std::cout << "Cant start listen to. Error #" << WSAGetLastError() << std::endl;
		closesocket(serverSocket);
		WSACleanup();
		return 1;
	}
	else std::cout << "Listening..." << std::endl;

	/*Подключение разных клиентов и выделение под каждого клиента отдельного потока*/
	sockaddr_in clientInfo;
	ZeroMemory(&clientInfo, sizeof(clientInfo));
	int clientInfo_size = sizeof(clientInfo);
	SOCKET clientConn;
	while (true) {
		clientConn = accept(serverSocket, (sockaddr*)&clientInfo, &clientInfo_size);
		if (clientConn != INVALID_SOCKET) {
			std::cout << "Connection to a Client successfully" << std::endl;
			std::thread(clientHandle, clientConn).detach();
		}
		else
		{
			std::cout << "Error with connection to CLient socket. Error #" << WSAGetLastError();
			closesocket(clientConn);
			closesocket(serverSocket);
			WSACleanup();
			return 1;
		}
	}
	closesocket(serverSocket);
	closesocket(clientConn);
	WSACleanup();
	return 0;
}



//---------------------------Example of sending and receiving JSON-----------------------------
/*json recv_json;
RecvJSON(clientConn, recv_json);
std::cout << recv_json.dump(4) << std::endl;

json answer;
answer["answer"] = "all good";
SendJSON(clientConn, answer);
*/

// -------------------------------Example sending and receiving str-----------------------------------------
//const int BUFF_SIZE = 1024; // size of buffer to exchange information between server and client
	//short packet_size = 0;

	/*std::vector<char> serverBuff(BUFF_SIZE), clientBuff(BUFF_SIZE);
	while (true) {
		packet_size = recv(clientConn, serverBuff.data(), serverBuff.size(), 0);
		std::cout << "Client's message: " << serverBuff.data() << std::endl;


		std::cout << "Your server message : ";
		fgets(clientBuff.data(), clientBuff.size(), stdin);
		if (clientBuff[0] == 'x' && clientBuff[1] == 'x' && clientBuff[2] == 'x') {
			shutdown(clientConn, SD_BOTH);
			closesocket(clientConn);
			closesocket(serverSocket);
			WSACleanup();
			return 0;
		}

		packet_size = send(clientConn, clientBuff.data(), clientBuff.size(), 0);
		if (packet_size == SOCKET_ERROR) {
			std::cout << "Cant send message to client. Error #" << WSAGetLastError();
			closesocket(clientConn);
			closesocket(serverSocket);
			WSACleanup();
			return 1;
		}
	}*/