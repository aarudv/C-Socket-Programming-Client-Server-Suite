# C Socket Programming Client-Server Suite

## Overview
This repository contains a progressive implementation of client-server architectures using C socket programming. The project evolves from handling basic single-request string manipulation to a fully multi-threaded environment supporting real-time chat between multiple clients.

## Project Structure
The project is divided into five distinct server implementations, demonstrating increasing complexity in network communication:

### Server 1
A basic server that receives alphanumeric strings, reverses the character order, and converts all letters to uppercase before returning them to the client.

### Server 2
Upgraded to handle persistent sessions with multiple requests, while logging the connected client's IP address, target port, and the length of each received message.

### Server 3
Introduces command parsing. Sending the command "Date" returns the server's current day, date, and time formatted with carriage returns and line feeds.

### Server 4
Expands command parsing to handle dynamic time-zone calculations. It processes commands like "Time", "Time GMT", or "Time JST" and calculates the correct hour offset based on a Malaysian base time.

### Server 5 & Clients (FirstClient.c, SecondClient.c)
A multi-threaded real-time chat room. The server acts as a relay, listening for and accepting connections from two clients, allowing continuous bidirectional messaging until a client disconnects.

All servers are designed to handle errors gracefully (such as invalid non-alphanumeric inputs) and terminate connection safely when receiving the "Exit Server" command.

## Technologies & Libraries Used

### Language
C.

### Environment
Built using standard libraries without relying on external third-party dependencies.

### Core Libraries
Utilizes standard networking and system headers including sys/socket.h, netinet/in.h, arpa/inet.h, unistd.h, and multithreading concepts to handle concurrency.

## How to Run

Clone the repository to your local machine.

Ensure you have a C compiler installed, such as the MinGW GCC compiler for Windows.

Open your terminal or an IDE like Visual Studio Code.

Compile the desired server file using a standard GCC command (e.g., gcc Server5.c -o server).

Compile the client files similarly (e.g., gcc FirstClient.c -o client1).

Run the server executable first to open the port.

Run the client executable(s) in a separate terminal window, ensuring you pass the correct network arguments to establish the socket connection.
