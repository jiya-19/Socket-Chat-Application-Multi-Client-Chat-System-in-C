#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#define close closesocket

#define MAX_C 10
#define MSG_SZ 1024

typedef struct {
    SOCKET s;
    char n[32];
} Cl;

Cl cl_list[MAX_C];
int cl_count = 0;
HANDLE mtx;

void send_all(char* msg, SOCKET sndr) {
    WaitForSingleObject(mtx, INFINITE);
    for (int i = 0; i < cl_count; i++) {
        if (cl_list[i].s != sndr) {
            send(cl_list[i].s, msg, strlen(msg), 0);
        }
    }
    ReleaseMutex(mtx);
}

DWORD WINAPI handle_cl(LPVOID arg) {
    SOCKET cl_s = *(SOCKET*)arg;
    char msg[MSG_SZ];
    char n[32];
    
    // Authentication
    recv(cl_s, msg, MSG_SZ, 0);
    char pass[32];
    sscanf(msg, "AUTH %31[^:]:%31s", n, pass);
    
    // Validate credentials
    FILE* f = fopen("users.txt", "r");
    int auth = 0;
    if (f) {
        char line[64];
        while (fgets(line, sizeof(line), f)) {
            line[strcspn(line, "\r\n")] = '\0';
            char file_user[32], file_pass[32];
            sscanf(line, "%31[^:]:%31s", file_user, file_pass);
            if (strcmp(n, file_user) == 0 && strcmp(pass, file_pass) == 0) {
                auth = 1;
                break;
            }
        }
        fclose(f);
    }
    
    if (auth) {
        send(cl_s, "AUTH_SUCCESS\n", 13, 0);
        WaitForSingleObject(mtx, INFINITE);
        strcpy(cl_list[cl_count].n, n);
        cl_list[cl_count].s = cl_s;
        cl_count++;
        ReleaseMutex(mtx);
        
        // Welcome message
        char w[100];
        snprintf(w, sizeof(w), "SERVER: Welcome %s!\n\n", n);
        send(cl_s, w, strlen(w), 0);
    } else {
        send(cl_s, "AUTH_FAILED\n", 12, 0);
        closesocket(cl_s);
        return 0;
    }
    
    // Message handling
    while (1) {
        int bt = recv(cl_s, msg, MSG_SZ, 0);
        if (bt <= 0) break;
        
        msg[bt] = '\0';
        
        // Private message
        if (msg[0] == '@') {
            char tgt[32], p_msg[MSG_SZ];
            sscanf(msg, "@%31s %[^\n]", tgt, p_msg);
            
            WaitForSingleObject(mtx, INFINITE);
            for (int i = 0; i < cl_count; i++) {
                if (strcmp(cl_list[i].n, tgt) == 0) {
                    char p[MSG_SZ];
                    snprintf(p, sizeof(p), "[PM from %s] %s\n\n", n, p_msg);
                    send(cl_list[i].s, p, strlen(p), 0);
                    break;
                }
            }
            ReleaseMutex(mtx);
        } 
        // Broadcast message
        else {
            char fmt[MSG_SZ];
            snprintf(fmt, sizeof(fmt), "%s: %s\n", n, msg);
            send_all(fmt, cl_s);
        }
    }
    
    // Client disconnected
    WaitForSingleObject(mtx, INFINITE);
    for (int i = 0; i < cl_count; i++) {
        if (cl_list[i].s == cl_s) {
            for (int j = i; j < cl_count - 1; j++) {
                cl_list[j] = cl_list[j + 1];
            }
            cl_count--;
            break;
        }
    }
    ReleaseMutex(mtx);
    
    closesocket(cl_s);
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);
    
    mtx = CreateMutex(NULL, FALSE, NULL);
    
    SOCKET srv_s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in srv_addr;
    
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(3000);
    srv_addr.sin_addr.s_addr = INADDR_ANY;
    
    bind(srv_s, (struct sockaddr*)&srv_addr, sizeof(srv_addr));
    listen(srv_s, 5);
    
    printf("Chat server started on port 3000\n");
    
    while (1) {
        SOCKET cl_s = accept(srv_s, NULL, NULL);
        HANDLE th;
        SOCKET* cl_ptr = malloc(sizeof(SOCKET));
        *cl_ptr = cl_s;
        CreateThread(NULL, 0, handle_cl, cl_ptr, 0, NULL);
    }
    
    closesocket(srv_s);
    WSACleanup();
    return 0;
}
