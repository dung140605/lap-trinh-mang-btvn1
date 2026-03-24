#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT 9003
#define BUFFER_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET client_sock;
    struct sockaddr_in server_addr;
    int server_len = sizeof(server_addr);
    char sendbuf[BUFFER_SIZE];
    char recvbuf[BUFFER_SIZE];
    int n;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    client_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_sock == INVALID_SOCKET) {
        printf("socket failed\n");
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    while (1) {
        printf("Enter message: ");
        if (fgets(sendbuf, BUFFER_SIZE, stdin) == NULL) {
            break;
        }

        int len = strlen(sendbuf);
        if (len > 0 && sendbuf[len - 1] == '\n') {
            sendbuf[len - 1] = '\0';
            len--;
        }

        sendto(client_sock, sendbuf, len, 0,
               (struct sockaddr *)&server_addr, server_len);

        n = recvfrom(client_sock, recvbuf, BUFFER_SIZE - 1, 0,
                     (struct sockaddr *)&server_addr, &server_len);

        if (n == SOCKET_ERROR) {
            printf("recvfrom failed\n");
            break;
        }

        recvbuf[n] = '\0';
        printf("Echo from server: %s\n", recvbuf);
    }

    closesocket(client_sock);
    WSACleanup();
    return 0;
}