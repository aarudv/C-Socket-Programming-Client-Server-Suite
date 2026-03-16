#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>//in
#pragma comment(lib, "Ws2_32.lib")

static void init_winsock() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        exit(EXIT_FAILURE);
    }
}

static void cleanup_winsock() {
    WSACleanup();
}

#define PORT 8080
char sendbuffer[1024];//buffer to hold the message to be sent to the server




DWORD WINAPI recv_loop(LPVOID arg){//thread function to receive messages
    SOCKET s=*(SOCKET*)arg;//get the socket from argument
    char buffer[1024];//buffer to hold received message
    while(1){
        int valread = recv(s, buffer, sizeof(buffer) - 1, 0);//receive message from server
        if(valread>0){
        buffer[valread] = '\0';//Null-terminate the received string
        printf("\nFriend: %s\n", buffer);//print the received message
        printf("\nEnter message: ");
        fflush(stdout);//Ensure prmpt is displayed before input
        }  
    }
    return 0;
}

























int main() {
    init_winsock();

    int client_fd;
    struct sockaddr_in server_address;
    char buffer[1024] = {0};
    

    // Create the socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == INVALID_SOCKET) {
        fprintf(stderr, "Socket creation failed: %d\n", WSAGetLastError());
        cleanup_winsock();
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(client_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        fprintf(stderr, "Connection failed: %d\n", WSAGetLastError());
        closesocket(client_fd);
        cleanup_winsock();
        exit(EXIT_FAILURE);
    }
    printf("Connected to the server.\n");

    HANDLE recv_thread = CreateThread(NULL, 0, recv_loop, &client_fd, 0, NULL);//start receiving thread




   while(1){//communication loop
    printf("\nEnter message: ");
    fflush(stdout);// Ensure prompt is displayed before input

    if(!fgets(sendbuffer, sizeof(sendbuffer), stdin)) break;// Read user input
    send(client_fd, sendbuffer, strlen(sendbuffer), 0);// Send message to server

    



    if(strncmp(sendbuffer, "Exit Server", 11) == 0) break;// Exit condition
   
    }

    shutdown(client_fd, SD_BOTH);//shutdown the connection
    WaitForSingleObject(recv_thread, INFINITE);//wait for receiving thread to finish
    CloseHandle(recv_thread);//close thread handle


    // Close the socket
    closesocket(client_fd);
    cleanup_winsock();

    return 0;
}