#include "logger.h"	
#ifdef _WIN32
#include <winsock2.h>
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#pragma comment (lib, "Ws2_32.lib")
#elif defined(__linux__)
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
typedef int SOCKET;
#define INVALID_SOCKET -1
typedef struct sockaddr_in SOCKADDR_IN;
typedef struct sockaddr SOCKADDR;
#define SOCKET_ERROR -1
#else
#error "Platform not supported"
#endif
#include <iostream>
#include <fstream>
#include <format>
#include <string>
class SocketConnection {
private:
	int port;
	std::string host;
	SOCKADDR_IN addr;
	SOCKET connection;
	bool connected = false;
#ifdef _WIN32
	WSADATA wsaData;
	bool winsockInitialized = false;
#endif
	int getPort() const {
		return port;
	}
	void setPort(int p) {
		port = p;
	}
	std::string getHost() const {
		return host;
	}
	void setHost(const std::string& h) {
		host = h;
	}
public:
	SocketConnection(const std::string& host, int port) {
		setHost(host);
		setPort(port);
		Logger::log(std::format("SocketConnection created for host: {}, port: {}", host, port));
	}
	~SocketConnection() {
		if (connected) {
#ifdef _WIN32
			closesocket(connection);
#else
			close(connection);
#endif
			Logger::log("Socket closed");
		}
		Logger::log("SocketConnection destroyed");
#ifdef _WIN32
		if (winsockInitialized) {
			WSACleanup();
			Logger::log("Winsock cleaned up");
		}

#endif

	}
	bool Conn() {
#ifdef _WIN32
		// ------------------------------------------------------------------------------------------
		// initialize Winsock
		// MAKEWORD(2, 2) is a version, 
		// and wsaData will be filled with initialized library information.
		
		// Handle failed initialization
		if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
			Logger::log("WSAStartup failed");
			return false;
		}
		winsockInitialized = true;
		Logger::log("WSAStartup succeed");
		int addrLen = sizeof(addr);
		//IN_ADDR ipvalue;
		addr.sin_addr.s_addr = inet_addr(host.c_str());
		addr.sin_port = htons(port);
		addr.sin_family = AF_INET;

		connection = socket(AF_INET, SOCK_STREAM, NULL);
		if (connection == INVALID_SOCKET) {
			Logger::log("Socket creation failed");
			return false;
		}
		if (connect(connection, (SOCKADDR*)&addr, addrLen) == 0) {
			Logger::log("Connected!");
			connected = true;
			return true;
		}
		else {
			Logger::log("Error Connecting to Host");
			closesocket(connection);
			connection = INVALID_SOCKET;
			return false;
		}
#endif
	}
};
class PortScanner {
public:
	PortScanner() {

	}
	~PortScanner() {
	}
	static void scan(const std::string& ipAddress, int startPort, int endPort) {
		// Implementation of port scanning logic
		for (int port = startPort; port <= endPort; ++port) {
			Logger::log(std::format("Scanning port {} on {}", port, ipAddress));
		}
	}
};
int main(int argc, char* argv[]) {
	SocketConnection s = SocketConnection("", 80);
#ifdef _WIN32
	Logger::log("Application started on Windows");
#elif defined(__linux__)
	Logger::log("Application started on Unix system");
#endif
	// Your code goes here
	PortScanner scanner;
	scanner.scan("127.0.0.1", 90, 99);
	return 0;
}