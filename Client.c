#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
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

    //this while loop is for communication with the server and getting user input
   while(1){//communication loop
    printf("\nEnter message: ");
    fflush(stdout);// Ensure prompt is displayed before input

    if(!fgets(sendbuffer, sizeof(sendbuffer), stdin)) break;// Read user input
    send(client_fd, sendbuffer, strlen(sendbuffer), 0);// Send message to server

    

    fd_set readfds;//`set of socket descriptors
    struct timeval tv;//Timeout structure
    FD_ZERO(&readfds);//clear the set
    FD_SET(client_fd, &readfds);// Add socket to set
    tv.tv_sec = 0;//5 seconds timeout
    tv.tv_usec = 200000;//200 milliseconds
    
    if (select(0, &readfds, NULL, NULL, &tv) > 0) {
        int valread = recv(client_fd, buffer, sizeof(buffer) - 1, 0);// Receive message from server
        if (valread > 0) {//if there is data recieved
            buffer[valread] = '\0';// Null-terminate the received string
            printf("Server: %s\n", buffer);
        }
    }


    if(strncmp(sendbuffer, "Exit Server", 11) == 0) break;// Exit condition
   
}

    // Close the socket
    closesocket(client_fd);
    cleanup_winsock();

    return 0;
}