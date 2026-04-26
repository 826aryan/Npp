#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // 1. Create a socket
    // socket(domain, type, protocol): Creates an endpoint for communication.
    // AF_INET specifies IPv4, SOCK_STREAM specifies reliable, connection-based byte streams (TCP).
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        std::cerr << "Failed to create socket." << std::endl;
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Connect to localhost

    // 2. Connect to the server
    // connect(socket, address, address_len): Initiates a connection on a socket.
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection to server failed." << std::endl;
        close(client_socket);
        return 1;
    }

    std::cout << "[CLIENT] Connected. Type message ('quit' to exit)" << std::endl;

    std::string message;
    char buffer[1024];

    // 3. Send and receive loop
    while (true) {
        std::getline(std::cin, message);
        
        // send(socket, buffer, length, flags): Transmits a message to the connected socket.
        send(client_socket, message.c_str(), message.length(), 0);

        if (message == "quit") {
            break;
        }

        memset(buffer, 0, sizeof(buffer));
        
        // recv(socket, buffer, length, flags): Receives a message from the connected socket.
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            std::cout << "Server disconnected or error." << std::endl;
            break;
        }
        
        std::string echo_str(buffer, bytes_received);
        std::cout << "[CLIENT] Echo: " << echo_str << std::endl;
    }

    // 4. Close the socket gracefully
    // close(fd): Closes the file descriptor, tearing down the connection.
    close(client_socket);

    return 0;
}
