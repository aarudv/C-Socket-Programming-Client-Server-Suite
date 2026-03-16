#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>  
#include <ws2tcpip.h>   
#include <ctype.h>
#include <time.h>

#pragma comment(lib, "Ws2_32.lib")  

#define close(fd) closesocket(fd)

// Automatic Winsock initialization and cleanup
static void init_winsock() __attribute__((constructor));
static void cleanup_winsock() __attribute__((destructor));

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

















//incase the client "\n" or "\r\n" at the end of the message, we need to remove them
void remove_newline(char *message)
{ int len = strlen(message);//get the length of the message
while(len >0 && (message[len-1]== '\n' || message[len-1]== '\r'))//check if the last character is "\n" or "\r"
{
    message[len-1]='\0'; //replace "\n" or "\r" with empty character
    len--;//move to the previous character
}
}


//to check if a string is alphanumeric
int alphanumeric_check(const char *message) {
    if(message == NULL || *message == '\0') {
        return 0; //empty string is not alphanumeric
    }
    while(*message) {
        if(!isalnum((unsigned char)*message)) {
            return 0; //non-alphanumeric character found
        }
        message++;//move to the next character
    }
    return 1;
}


//to convert all the letter in a string to uppercase
void uppercase(char *message)
{ while(*message){
    *message = toupper((unsigned char)*message);//convert the letters to uppercase
    message++;//move to the next character
}}


//to reverse the message
void reverse(char *message)
{ int i=0; //start the index from the beginning
  int j=strlen(message)-1; //start the index from the end
  char temp; 
  while(i<j){
    temp=message[i];//swap the characters
    message[i]=message[j];//place the end character at the start
    message[j]=temp;//place the start character at the end
    i++;//move to next character
    j--;//move to the previous character
  }
}


//get timezone from GMT in hours
int timezone_offset(const char *tz){
    if(strcmp(tz, "PST")==0) return -8;
    if(strcmp(tz, "MST")==0) return -7;
    if(strcmp(tz, "CST")==0) return -6;
    if(strcmp(tz, "EST")==0) return -5;
    if(strcmp(tz, "GMT")==0) return 0;
    if(strcmp(tz, "CET")==0) return 1;
    if(strcmp(tz, "MSK")==0) return 3;
    if(strcmp(tz, "JST")==0) return 9;
    if(strcmp(tz, "AEDT")==0) return 11;
    return 9999;//invalid timezone
}















#define PORT 8080 //Port number for the server
#define MAX_CLIENTS 2//Maximum number of clients
SOCKET client_sockets[MAX_CLIENTS] = {INVALID_SOCKET, INVALID_SOCKET};//array to store client sockets
int client_count = 0;//current number of clients connected

int main() {
    SOCKET server_fd, new_socket;//server socket and client socket
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // 2. Bind socket to an IP/Port
    address.sin_family = AF_INET;          // IPv4
    address.sin_addr.s_addr = INADDR_ANY;  // Any IP address
    address.sin_port = htons(PORT);        // Host to Network Short

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Listen for incoming connections
    if (listen(server_fd, 2) < 0)//maximum 2 pending connections
    {
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);




















int shutdown_server=0;//flag

while(!shutdown_server){//main server loop


    //this loop waits for the 2 clients to connect
    while(client_count<MAX_CLIENTS && !shutdown_server){//wait for the clients to connect
        struct sockaddr_in client_address;//client address structure
        int client_lan=sizeof(client_address);//length of client address structure
        new_socket = accept(server_fd, (struct sockaddr *)&client_address, &client_lan);//accept a new connection
        if (new_socket == INVALID_SOCKET) {//check if accept failed
            perror("Accept failed");
            continue;
    }
    
    //this section store the new client socket. client socket are used to communicate witht the clients
    int idx=client_count;//index of the new client
    client_sockets[idx]=new_socket;//store the new client socket
    client_count++;


    //print the information of the connected client
    printf("Client %d connected from %s:%d\n", idx+1, inet_ntoa(client_address.sin_addr),ntohs(client_address.sin_port)); //print client info
    if(client_count<MAX_CLIENTS){
        printf("Waiting for another client to connect...\n");
    }

    }

    if(client_count<2) break; //exit if server is to be shutdown


    //this is the main communication loop between the 2 clients and the server
    while(!shutdown_server){

        //this section uses select to monitor the client sockets for incoming messages
        fd_set readfds;//set of socket descriptors
        FD_ZERO(&readfds);//clear the set
        for(int i=0; i<MAX_CLIENTS; i++){
            if(client_sockets[i] != INVALID_SOCKET){//check if the client socket is valid
                FD_SET(client_sockets[i], &readfds);//add client socket to the set
            }
        }

        
        int ready  = select(0, &readfds, NULL, NULL, NULL);//wait for an activity on one of the sockets
        if (ready == SOCKET_ERROR) {//check if select failed
            perror("Select failed");
            break;
        }


        //this for loop checks each client socket for incoming messages
        for(int i=0; i<MAX_CLIENTS; i++){//check for each client
            if(FD_ISSET(client_sockets[i], &readfds)){//if the client socket is ready for reading

                int n=recv(client_sockets[i], buffer, sizeof(buffer)-1, 0);//receive message from client
                if(n <= 0){//check if recv failed or connection closed
                    printf("Client %d disconnected.\n", i+1);
                    close(client_sockets[i]);//close the client socket
                    client_sockets[i] = INVALID_SOCKET;//mark the socket as invalid
                    client_count--;//decrement the client count

                    if(client_count==0){//if both clients disconnected
                        printf("Both clients disconnected. Waiting for new clients to connect...\n");
                        shutdown_server=0;//reset the shutdown flag
                    }
                    continue;   
                }

                
                buffer[n]='\0'; //null terminate the received string
                remove_newline(buffer); //remove newline characters
                




                //check if the client wants to exit the server and if so, handle the disconnection but not shutdown immediately unless both clients disconnected
                if(strcmp(buffer, "Exit Server")==0){
                    int other=1-i;//index of the other client

                    //tell the client who typed "Exit Server"
                    const char *self_message = "Server is shutting down as you requested.\n";//send shutdown message to the client
                    send(client_sockets[i], self_message, strlen(self_message), 0);//send shutdown message to the client
                    
                    //this tell the other client about their friend disconnecting
                    if(client_sockets[other] != INVALID_SOCKET){
                        const char *other_message = "The other client has disconnected.\n";//send shutdown message to the other client
                        send(client_sockets[other], other_message, strlen(other_message), 0);//send shutdown message to the other client
                    }

                    close(client_sockets[i]);//close the client socket
                    client_sockets[i] = INVALID_SOCKET;//mark the socket as invalid
                    client_count--;//decrement the client count

                    //only shutdown server if both clients disconnected
                    if(client_count==0){shutdown_server=1;}//if both clients disconnected, set shutdown flag
                    continue;
                }

                int other=1-i; //index of the other client
                send(client_sockets[other], buffer, strlen(buffer), 0);
                
                printf("Relayed from Client %d to Client %d: %s\n", i+1, other+1, buffer);
            }
        }
    }


    //cleanup client sockets after communication ends
    close(client_sockets[0]);
    close(client_sockets[1]);
    client_sockets[0] = INVALID_SOCKET;
    client_sockets[1] = INVALID_SOCKET;
    client_count = 0;

}
















 




 // Close the server socket
    close(server_fd);

    return 0;
}