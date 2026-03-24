#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 9001
#define BUFFER_SIZE 65536

int main() {
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int total = 0, n;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        printf("socket failed\n");
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("bind failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    if (listen(server_fd, 5) == SOCKET_ERROR) {
        printf("listen failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("info_server listening on port %d...\n", PORT);

    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == INVALID_SOCKET) {
        printf("accept failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    while ((n = recv(client_fd, buffer + total, BUFFER_SIZE - 1 - total, 0)) > 0) {
        total += n;
    }
    buffer[total] = '\0';

    char *line = strtok(buffer, "\n");
    if (line != NULL) {
        printf("%s\n", line);
        line = strtok(NULL, "\n");
    }

    while (line != NULL) {
        char *sep = strchr(line, '|');
        if (sep != NULL) {
            *sep = '\0';
            printf("%s - %s bytes\n", line, sep + 1);
        }
        line = strtok(NULL, "\n");
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}