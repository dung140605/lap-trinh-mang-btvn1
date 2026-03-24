#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <direct.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 9001
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 65536

int main() {
    WSADATA wsa;
    SOCKET sockfd;
    struct sockaddr_in server_addr;
    char sendbuf[BUFFER_SIZE];
    char cwd[MAX_PATH];
    WIN32_FIND_DATA findFileData;
    HANDLE hFind;
    int len = 0;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    if (_getcwd(cwd, sizeof(cwd)) == NULL) {
        printf("getcwd failed\n");
        WSACleanup();
        return 1;
    }

    len += snprintf(sendbuf + len, BUFFER_SIZE - len, "%s\n", cwd);

    hFind = FindFirstFile("*", &findFileData);
    if (hFind == INVALID_HANDLE_VALUE) {
        printf("FindFirstFile failed\n");
        WSACleanup();
        return 1;
    }

    do {
        if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            LARGE_INTEGER fileSize;
            fileSize.HighPart = findFileData.nFileSizeHigh;
            fileSize.LowPart = findFileData.nFileSizeLow;

            len += snprintf(
                sendbuf + len,
                BUFFER_SIZE - len,
                "%s|%lld\n",
                findFileData.cFileName,
                fileSize.QuadPart
            );

            if (len >= BUFFER_SIZE - 200) {
                break;
            }
        }
    } while (FindNextFile(hFind, &findFileData) != 0);

    FindClose(hFind);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == INVALID_SOCKET) {
        printf("socket failed\n");
        WSACleanup();
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("connect failed\n");
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    send(sockfd, sendbuf, strlen(sendbuf), 0);

    closesocket(sockfd);
    WSACleanup();
    return 0;
}