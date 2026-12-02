#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")

int main()
{
	const int port = 54000;

	std::cout << "Server starting..." << "\n";
	std::cout << "Port: " << port << "\n";

	WSADATA networkData{};
	int result = WSAStartup(MAKEWORD(2, 2), &networkData);

	if (result != 0)
	{
		std::cout << "Winsock error: " << result << "\n";
		return 1;
	}

	std::cout << "Winsock ready\n";

	SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (serverSocket == INVALID_SOCKET)
	{
		std::cout << "Socket error: " << WSAGetLastError() << "\n";
		WSACleanup();
		return 1;
	}

	std::cout << "Socket created\n";

	sockaddr_in serverAddress{};
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(port);
	serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	int bindResult = bind(
		serverSocket,
		reinterpret_cast<const sockaddr*>(&serverAddress),
		sizeof(serverAddress)
	);

	if (bindResult == SOCKET_ERROR)
	{
		std::cout << "Bind error: " << WSAGetLastError() << "\n";
		closesocket(serverSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "Bound to 127.0.0.1:" << port << "\n";

	int listenResult = listen(serverSocket, SOMAXCONN);

	if (listenResult == SOCKET_ERROR)
	{
		std::cout << "Listen error: " << WSAGetLastError() << "\n";
		closesocket(serverSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "Waiting for a client...\n";
	
	SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);

	if (clientSocket == INVALID_SOCKET)
	{
		std::cout << "Accept error: " << WSAGetLastError() << "\n";
		closesocket(serverSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "Client connected!\n";

	char buffer[3]{};

	while (true)
	{
		int receivedBytes = recv(clientSocket, buffer, sizeof(buffer), 0);

		if (receivedBytes == SOCKET_ERROR)
		{
			std::cout << "Receive error: " << WSAGetLastError() << "\n";
			closesocket(clientSocket);
			closesocket(serverSocket);
			WSACleanup();
			return 1;
		}

		if (receivedBytes == 0)
		{
			std::cout << "Client finished sending";
			break;
		}

		std::cout << "Received: ";
		std::cout.write(buffer, receivedBytes);
		std::cout << "\n";

		int sentBytes = send(clientSocket, buffer, receivedBytes, 0);

		if (sentBytes == SOCKET_ERROR)
		{
			std::cout << "Send error: " << WSAGetLastError() << "\n";
			closesocket(clientSocket);
			closesocket(serverSocket);
			WSACleanup();
			return 1;
		}

		std::cout << "Bytes sent: " << sentBytes << "\n";
	}

	closesocket(clientSocket);

	closesocket(serverSocket);

	WSACleanup();

	return 0;
}