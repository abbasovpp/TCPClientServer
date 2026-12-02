#include <iostream>
#include <string>
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")

int main()
{
	const std::size_t maxMessageSize = 100;
	const unsigned short serverPort = 54000;

	WSADATA networkData{};
	int result = WSAStartup(MAKEWORD(2, 2), &networkData);

	if (result != 0)
	{
		std::cout << "Winsock error: " << result << "\n";
		return 1;
	}

	std::cout << "Winsock ready\n";

	SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (clientSocket == INVALID_SOCKET)
	{
		std::cout << "Socket error: " << WSAGetLastError() << "\n";
		WSACleanup();
		return 1;
	}

	std::cout << "Socket created\n";

	sockaddr_in serverAddress{};
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(serverPort);
	serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	std::cout << "Connecting to 127.0.0.1:" << serverPort << "\n";

	int connectResult = connect(
		clientSocket,
		reinterpret_cast<const sockaddr*>(&serverAddress),
		sizeof(serverAddress)
	);

	if (connectResult == SOCKET_ERROR)
	{
		int errorCode = WSAGetLastError();

		if (errorCode == WSAECONNREFUSED)
		{
			std::cout << "Connection refused. Check the server address and port.\n";
		}

		else
		{
			std::cout << "Connect error: " << errorCode << "\n";
		}

		closesocket(clientSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "Connected to server!\n";

	std::string text;

	std::cout << "Enter message: ";
	std::getline(std::cin, text);

	if (text.empty())
	{
		std::cout << "Message is empty\n";
		closesocket(clientSocket);
		WSACleanup();
		return 0;
	}

	if (text.size() > maxMessageSize)
	{
		std::cout << "Message is too long.\n";
		closesocket(clientSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "You entered: " << text << "\n";

	int sentBytes = send(
		clientSocket, 
		text.c_str(), 
		static_cast<int>(text.size()),
		0
	);

	if (sentBytes == SOCKET_ERROR)
	{
		std::cout << "Send error: " << WSAGetLastError() << "\n";
		closesocket(clientSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "Bytes sent: " << sentBytes << "\n";

	int shutdownResult = shutdown(clientSocket, SD_SEND);

	if (shutdownResult == SOCKET_ERROR)
	{
		std::cout << "Shutdown error: " << WSAGetLastError() << "\n";
		closesocket(clientSocket);
		WSACleanup();
		return 1;
	}

	std::cout << "Sending finished. Waiting for reply...\n";

	char buffer[4]{};

	int totalReceivedBytes = 0;
	
	std::string reply;

	while (true)
	{
		int receivedBytes = recv(clientSocket, buffer, sizeof(buffer), 0);

		if (receivedBytes == SOCKET_ERROR)
		{
			std::cout << "\nReceive error: " << WSAGetLastError() << "\n";
			closesocket(clientSocket);
			WSACleanup();
			return 1;
		}

		if (receivedBytes == 0)
		{
			break;
		}

		reply.append(buffer, receivedBytes);

		totalReceivedBytes += receivedBytes;

		std::cout << "Received " << receivedBytes << " bytes: [";
		std::cout.write(buffer, receivedBytes);
		std::cout << "]\n";
	}

	if (reply == text)
	{
		std::cout << "Echo matches\n";
	}

	else
	{
		std::cout << "Echo differs\n";
	}

	std::cout << "Full reply: " << reply << "\n";

	std::cout << "\nTotal bytes received: " << totalReceivedBytes;

	std::cout << "\nServer finished sending\n";

	closesocket(clientSocket);
	WSACleanup();

	return 0;
}