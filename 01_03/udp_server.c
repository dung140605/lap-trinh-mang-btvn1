#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT 9003
#define BUFFER_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET server_sock;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int n;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    server_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (server_sock == INVALID_SOCKET) {
        printf("socket failed\n");
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("bind failed\n");
        closesocket(server_sock);
        WSACleanup();
        return 1;
    }

    printf("udp_server listening on port %d...\n", PORT);

    while (1) {
        n = recvfrom(server_sock, buffer, BUFFER_SIZE - 1, 0,
                     (struct sockaddr *)&client_addr, &client_len);

        if (n == SOCKET_ERROR) {
            printf("recvfrom failed\n");
            break;
        }

        buffer[n] = '\0';
        printf("Received: %s\n", buffer);

        sendto(server_sock, buffer, n, 0,
               (struct sockaddr *)&client_addr, client_len);
    }

    closesocket(server_sock);
    WSACleanup();
    return 0;
}