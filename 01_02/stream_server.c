#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 9002
#define BUFFER_SIZE 1024

int count_pattern(char *buffer, char *pattern) {
    int count = 0;
    int len = strlen(pattern);

    for (int i = 0; buffer[i]; i++) {
        if (strncmp(&buffer[i], pattern, len) == 0)
            count++;
    }

    return count;
}

int main() {
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);

    char buffer[BUFFER_SIZE];
    char remain[20] = "";
    char combined[BUFFER_SIZE + 20];

    int total = 0;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("stream_server listening on port %d...\n", PORT);

    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);

    while (1) {
        int n = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);

        if (n <= 0) break;

        buffer[n] = '\0';

        sprintf(combined, "%s%s", remain, buffer);

        total += count_pattern(combined, "0123456789");

        printf("Count = %d\n", total);

        int len = strlen(combined);

        if (len >= 9)
            strcpy(remain, combined + len - 9);
        else
            strcpy(remain, combined);
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();

    return 0;
}