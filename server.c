#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

int main() {

    WSADATA wsa;
    SOCKET server_socket, client_socket;

    struct sockaddr_in server, client;

    int client_len;
    char message[] = "Hello from server";


    WSAStartup(MAKEWORD(2,2), &wsa);


    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(server_socket == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Socket created\n");

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    if(bind(server_socket, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("Bind failed\n");
        return 1;
    }

    printf("Bind successful\n");


    listen(server_socket, 3);

    printf("Waiting for client...\n");

    client_len = sizeof(client);


    client_socket = accept(server_socket,
                           (struct sockaddr*)&client,
                           &client_len);

    if(client_socket == INVALID_SOCKET) {
        printf("Accept failed\n");
        return 1;
    }

    printf("Client connected\n");

    send(client_socket, message, sizeof(message), 0);


    closesocket(client_socket);
    closesocket(server_socket);

    WSACleanup();

    return 0;
}