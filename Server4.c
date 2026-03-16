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















#define PORT 8080  // Port number for the server

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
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
    if (listen(server_fd, 1) < 0) {
        
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);





















    int shutdown_server=0;//flag to indicate if the server should be shutdown
    
    while(!shutdown_server){

        struct sockaddr_in client_address; //to store client address
        socklen_t client_len=sizeof(client_address); //length of the client address structure

        new_socket = accept(server_fd, (struct sockaddr *)&client_address, &client_len);//accept a new connection
        if (new_socket == -1) {
            perror("Accepting connection failed");//print error message
            continue; //continue to accept new connections
        }

        char *client_ip = inet_ntoa(client_address.sin_addr);//get the client IP address
        printf("Connection accepted from %s:%d\n", client_ip, ntohs(client_address.sin_port));//print the client IP and portgcc./client.exe




        while(1){
        int message_length = recv(new_socket, buffer, sizeof(buffer) - 1, 0); //receive message from client
        if(message_length ==0){printf("Client disconnected.\n"); break;}//if the client disconnected, break the loop
        if(message_length <0){printf("Receiving message failed.\n"); break;}//if receiving message failed, break the loop

        buffer[message_length] = '\0';//only keep the valid part of the buffer
        printf("Received from client: %s\n", buffer);


        //remove newline characters from the message
        remove_newline(buffer);
        

        //print the length of the message after removing newline characters
        printf("Message lenght: %d\n", (int)strlen(buffer));


        //check if the message is "Exit Server"
        if(strcmp(buffer, "Exit Server")==0)//if the message is "Exit Server"
        {
            const char *exit_message = "Server is shutting down";//message to be sent to the client before exiting
            send(new_socket, exit_message, strlen(exit_message), 0);//send the exit message to the client
            printf("Sent to client: %s\n", exit_message);//print the exit message on the server side
            shutdown_server=1;//set the shutdown flag to true
            break;
        }


        if (strcmp(buffer, "Date")==0)//if the message is "Date"
        {
            time_t rawtime;//variable to store the raw time
            struct tm * timeinfo;//variable to store the time information
            char time_string[128];//string to store the formatted time
            time(&rawtime);//get the current time
            timeinfo = localtime(&rawtime);//get the local time

            if(timeinfo ==NULL){
                const char *error_message = "Error getting date and time.";
                send(new_socket, error_message, strlen(error_message), 0);//send the error message to the client
                printf("Sent to client: %s\n", error_message);//print the sent message on the server side
                continue; //skip further processing for this message
            }

            //format the date and the time
            strftime(time_string, sizeof(time_string), "%a %b %d %H:%M:%S %Y", timeinfo);//format: Day Mon DD HH:MM:SS YYYY
            snprintf(buffer, sizeof(buffer), "%s GMT+8\r\n", time_string);//add GMT+8 to the formatted time
            send(new_socket, buffer, strlen(buffer), 0);//send the formatted time to the client
            printf("Sent to client: %s\n", buffer);//print the sent message on the server side
            continue;//skip further processing for this message
        }


        if(strncmp(buffer, "Time", 4)==0)
        {
            char cmd[16];
            char tz[8];
            char extra[16];
            int parts = sscanf(buffer, "%s %s %s", cmd, tz, extra);

            time_t rawtime;//variable to store the raw time
            time(&rawtime);//get the current time

            if(parts==1)
            {
                struct tm *timeinfo = localtime(&rawtime);//get the local time
                if(timeinfo == NULL) {
                    const char *error_message = "Error getting time.";//in case of error, send an error message to the client
                    send(new_socket, error_message, strlen(error_message), 0);//send the error message to the client
                    printf("Sent to client: %s\n", error_message);//print the sent message on the server side
                    continue; //skip further processing for this message
                }
                char time_string[64];//string to store the formatted time
                strftime(time_string, sizeof(time_string), "%H:%M:%S", timeinfo);//format the time as HH:MM:SS
                snprintf(buffer, sizeof(buffer), "%s\r\n", time_string);//add carriage return and newline
                send(new_socket, buffer, strlen(buffer), 0);//send the formatted time to the client
                printf("Sent to client: %s\n", buffer);//print the sent message on the server side
                continue;
            }

            if(parts >= 2)
            {
                int offset = timezone_offset(tz);//get the timezone offset
                if(offset == 9999){
                    const char *error_message = "Error: Invalid timezone.";//in case of invalid timezone, send an error message to the client
                    send(new_socket, error_message, strlen(error_message), 0);//send the error message to the client
                    printf("Sent to client: %s\n", error_message);//print the sent message on the server side
                    continue; //skip further processing for this message
                }

                time_t adjusted_time = rawtime + (offset * 3600);//adjust the time based on the timezone offset
                struct tm *timeinfo = gmtime(&adjusted_time);//get the adjusted time in GMT
                if(timeinfo == NULL) {
                    const char *error_message = "Error getting time.";//in case of error, send an error message to the client
                    send(new_socket, error_message, strlen(error_message), 0);//send the error message to the client
                    printf("Sent to client: %s\n", error_message);//print the sent message on the server side
                    continue; //skip further processing for this message
                }
                char time_string[64];//string to store the formatted time
                strftime(time_string, sizeof(time_string), "%H:%M:%S", timeinfo);//format the time as HH:MM:SS
                snprintf(buffer, sizeof(buffer), "%s %s\r\n", time_string, tz);//add carriage return and
                send(new_socket, buffer, strlen(buffer), 0);//send the formatted time to the client
                printf("Sent to client: %s\n", buffer);//print the sent message on the
                continue;}

        }


        //check if the message is alphanumeric or not
        if(!alphanumeric_check(buffer)){
            const char *error_message = "Error: Non-alphanumeric characters detected.";//in case of non-alphanumeric characters, send an error message to the client
            send(new_socket, error_message, strlen(error_message), 0);//send the error message to the client
            printf("Sent the error to client: %s\n", error_message);
            continue; //skip further processing for this message
        }




        //covert the message to uppercase and reverse it
        uppercase(buffer);
        reverse(buffer);


        //send the reply back to the client
        send(new_socket, buffer, strlen(buffer), 0);//send the processed message back to the client
        printf("Sent to client: %s\n", buffer);//print the sent message on the server side

    }
        close(new_socket);//close the client socket
    }














 




 // Close the server socket
    close(server_fd);

    return 0;
}