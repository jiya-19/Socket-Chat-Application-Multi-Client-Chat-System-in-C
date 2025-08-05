#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#define close closesocket

#define BUF_SIZE 1024


SOCKET s;
char user[32];

DWORD WINAPI re_msg(LPVOID arg) {
    char buf[BUF_SIZE];
    while (1) {
        int len = recv(s, buf, BUF_SIZE, 0);
        if (len <= 0) {
            printf("Disconnected from server\n");
            exit(0);
        }
        buf[len] = '\0';
        printf("%s", buf);
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);
    struct sockaddr_in ser_add;
    
    s = socket(AF_INET, SOCK_STREAM, 0);
    ser_add.sin_family = AF_INET;
    ser_add.sin_port = htons(3000);
    inet_pton(AF_INET, "127.0.0.1", &ser_add.sin_addr);
    
    connect(s, (struct sockaddr*)&ser_add, sizeof(ser_add));
    
    // Authentication
    printf("Username: ");
    fgets(user, sizeof(user), stdin);
    user[strcspn(user, "\n")] = '\0';
    
    char pass[32];
    printf("Password: ");
    fgets(pass, sizeof(pass), stdin);
    pass[strcspn(pass, "\n")] = '\0';
    // Send authentication request and wait for server response
    char au[64];
    snprintf(au, sizeof(au), "AUTH %s:%s\n", user, pass); // Ensure newline for proper server parsing
    send(s, au, strlen(au), 0);
    char r[64];
    int len = recv(s, r, sizeof(r) - 1, 0);
    if (len <= 0) { // Handle case where server closes connection
        printf("Error receiving authentication response or server disconnected\n");
        closesocket(s);
        exit(1);
    }
    r[len] = '\0';

    // Trim trailing whitespace or newline characters
    r[strcspn(r, "\r\n")] = '\0';

    if (strcmp(r, "AUTH_SUCCESS") == 0) {
        printf("Authentication successful! Welcome to the chatroom, %s.\n", user);
    } else {
        printf("Authentication failed: Wrong username or password\n");
        closesocket(s);
        exit(1);
    }
    
    // Start message receiver thread
    HANDLE th = CreateThread(NULL, 0, re_msg, NULL, 0, NULL);
    
    // Message input loop
    char buf[BUF_SIZE];
    while (1) {
        fgets(buf, BUF_SIZE, stdin);
        buf[strcspn(buf, "\n")] = '\0';
        
        if (strcmp(buf, "exit") == 0) break;
        
        send(s, buf, strlen(buf), 0);
    }
    
    closesocket(s);
    return 0;
}
