#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 9002

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in server;

    char *data[] = {
        "SOICTSOICT01234567890123456789012345",
        "6789SOICTSOICTSOICT01234567890123456",
        "789012345678901234567890123456789012",
        "3456789SOICTSOICT0123456789012345678"
    };

    int size = 4;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    for (int i = 0; i < size; i++) {
        send(sock, data[i], strlen(data[i]), 0);
        Sleep(1000);
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}