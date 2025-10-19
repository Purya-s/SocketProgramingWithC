/*
	Create a TCP socket
*/

#include<stdio.h>
#include<winsock2.h>
#include <WS2tcpip.h>


#pragma comment(lib,"ws2_32.lib") //Winsock Library

int main(int argc, char* argv[])
{
	WSADATA wsa;
	SOCKET s;
	struct sockaddr_in server;
	char* message, server_reply[2000];
	int recv_size;
	char* hostname = "www.google.com";
	char ip[INET6_ADDRSTRLEN];
	struct hostent* he;
	struct in_addr** addr_list;
	struct addrinfo * result = NULL;
	int i;

	printf("\nInitialising Winsock...");
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
	{
		printf("Failed. Error Code : %d", WSAGetLastError());
		return 1;
	}

	printf("Initialised.\n");

	struct addrinfo hints;
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;        // IPv4 only
	hints.ai_socktype = SOCK_STREAM;  // TCP

	int res = getaddrinfo(hostname, "80", &hints, &result);
	if (res != 0)
	{
		//gethostbyname failed
		printf("gethostbyname failed : %d", WSAGetLastError());
		return 1;
	}

	//Cast the h_addr_list to in_addr , since h_addr_list also has the ip address in long format only
	struct sockaddr_in* ipv4 = (struct sockaddr_in*)result->ai_addr;

	InetNtop(AF_INET, &ipv4->sin_addr, ip, sizeof(ip));

	printf("%s resolved to : %s\n", hostname, ip);

	//Create a socket
	if ((s = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET)
	{
		printf("Could not create socket : %d", WSAGetLastError());
	}

	printf("Socket created.\n");


	// Correct inet_pton usage:
	if (inet_pton(AF_INET, ip, &server.sin_addr) <= 0) {
		printf("Invalid address or address not supported\n");
		return 1;
	}
	server.sin_family = AF_INET;
	server.sin_port = htons(80);

	//Connect to remote server
	if (connect(s, (struct sockaddr*)&server, sizeof(server)) < 0)
	{
		puts("connect error");
		printf(" Connection failed: %d\n", WSAGetLastError());
		closesocket(s);
		WSACleanup();
		return 1;
	}

	puts("Connected");

	//Send some data
	message = "GET / HTTP/1.1\r\n\r\n";
	if (send(s, message, strlen(message), 0) < 0)
	{
		puts("Send failed");
		return 1;
	}
	puts("Data Send\n");

	//Receive a reply from the server
	if ((recv_size = recv(s, server_reply, 2000, 0)) == SOCKET_ERROR)
	{
		puts("recv failed");
	}

	puts("Reply received\n");

	//Add a NULL terminating character to make it a proper string before printing
	server_reply[recv_size] = '\0';
	puts(server_reply);

	closesocket(s);
	WSACleanup();

	return 0;
}









//int main() {
//
//    WSADATA wsaData;
//    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
//    if (wsaResult != 0) {
//        printf("WSAStartup failed: %d\n", wsaResult);
//        return 1;
//    }
//
//
//    SOCKET socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
//
//    if (socketFileDescriptor == INVALID_SOCKET) {
//        printf("Socket creation failed: %d\n", WSAGetLastError());
//        WSACleanup();
//        return 1;
//    }
//
//    char* ip = "127.0.0.1";
//    struct sockaddr_in address;
//    address.sin_family = AF_INET;
//    address.sin_port = htons(2000);
//    InetPton(AF_INET, "127.0.0.1", &address.sin_addr.s_addr);
//
//
//
//    int result = connect(socketFileDescriptor, (struct sockaddr*)&address, sizeof(address));
//
//    if (result == SOCKET_ERROR) {
//        printf(" Connection failed: %d\n", WSAGetLastError());
//        closesocket(socketFileDescriptor);
//        WSACleanup();
//        return 1;
//    }
//
//
//    const char* message = "jkjkjkj";
//
//    send(socketFileDescriptor, message, strlen(message), 0);
//
//    //char buffer[1024];
//
//    //int bytesReceived = recv(socketFileDescriptor, buffer, sizeof(buffer) - 1, 0);
//
//    //if (bytesReceived > 0) {
//    //    buffer[bytesReceived] = '\0';  // <-- null terminate!
//    //    printf("Response was:\n%s\n", buffer);
//    //}
//    //else if (bytesReceived == 0) {
//    //    printf("Connection closed by the server.\n");
//    //}
//    //else {
//    //    printf("recv failed: %d\n", WSAGetLastError());
//    //}
//    closesocket(socketFileDescriptor);
//    WSACleanup();
//
//
//    return 0;
//}




//struct sockaddr_in* createIPv4Address(char* ip, int port);
//int createTCPIPv4Socket();
//
//struct sockaddr_in* createIPv4Address(char* ip, int port) {
//
//    struct sockaddr_in* address = malloc(sizeof(struct sockaddr_in));
//
//    if (address == NULL) {
//        fprintf(stderr, "Memory allocation failed for sockaddr_in\n");
//        return NULL;
//    }
//
//    address -> sin_family = AF_INET;
//    address -> sin_port = htons(port);
//
//    InetPton(AF_INET, ip, &address -> sin_addr.s_addr);
//
//    return address;
//}
//
//int createTCPIPv4Socket() {
//    return socket(AF_INET, SOCK_STREAM, 0);
//}
//
//
//int main() {
//
//    WSADATA wsaData;
//    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
//    if (wsaResult != 0) {
//        printf("WSAStartup failed: %d\n", wsaResult);
//        return 1;
//    }
//
//
//    int socketFileDescriptor = createTCPIPv4Socket();
//
//    if (socketFileDescriptor == INVALID_SOCKET) {
//        printf("Socket creation failed: %d\n", WSAGetLastError());
//        WSACleanup();
//        return 1;
//    }
//
//    struct sockaddr_in* address = createIPv4Address("142.250.80.78", 80);
//    
//
//
//
//    int result = connect(socketFileDescriptor, (struct sockaddr*)address, sizeof(*address));
//
//    if (result == 0)
//        printf("connection success!");
//    else {
//        printf("Connection failed: %d\n", WSAGetLastError());
//        closesocket(socketFileDescriptor);
//        WSACleanup();
//        free(address);
//        return 1;
//    }
//
//
//    char* message;
//    message = "GET \\ HTTP/1.1\r\nHOST:google.com\r\n\r\n";
//
//    send(socketFileDescriptor, message, strlen(message), 0);
//
//    char buffer[1024];
//
//    recv(socketFileDescriptor, buffer, 1024, 0);
//
//    printf("Respons was \n");
//    printf("%s", buffer);
//
//
//    /*closesocket(socketFileDescriptor);
//    WSACleanup();*/
//
//    return 0;
//}







