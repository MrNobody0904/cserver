#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

int main() {

    WSADATA wsa;
    SOCKET client_socket;

    struct sockaddr_in server;

    char buffer[1024];

  
    WSAStartup(MAKEWORD(2,2), &wsa);
    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(client_socket == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        return 1;
    }


    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");


    if(connect(client_socket,
              (struct sockaddr*)&server,
              sizeof(server)) < 0) {

        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to server\n");

    recv(client_socket, buffer, sizeof(buffer), 0);

    printf("Server says: %s\n", buffer);


    closesocket(client_socket);

    WSACleanup();

    return 0;
}