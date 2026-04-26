#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // 1. Create a socket
    // socket(domain, type, protocol): Creates an endpoint for communication.
    // AF_INET specifies IPv4, SOCK_STREAM specifies reliable, two-way, connection-based byte streams (TCP).
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "Failed to create socket." << std::endl;
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Bind to localhost
    server_addr.sin_port = htons(8080); // Port 8080

    // 2. Bind the socket to the IP and port
    // bind(socket, address, address_len): Assigns the specified address to the socket.
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Bind failed." << std::endl;
        close(server_fd);
        return 1;
    }

    // 3. Listen for incoming connections
    // listen(socket, backlog): Marks the socket as a passive socket that will be used to accept incoming connection requests.
    if (listen(server_fd, 3) < 0) {
        std::cerr << "Listen failed." << std::endl;
        close(server_fd);
        return 1;
    }

    // 4. Accept an incoming connection
    // accept(socket, address, address_len): Extracts the first connection request on the queue of pending connections, creates a new connected socket.
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_socket = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
    if (client_socket < 0) {
        std::cerr << "Accept failed." << std::endl;
        close(server_fd);
        return 1;
    }

    std::cout << "[SERVER] Client connected" << std::endl;

    char buffer[1024];
    
    // 5. Receive and send (echo) loop
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        
        // recv(socket, buffer, length, flags): Receives messages from a connected socket.
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes_received <= 0) {
            break;
        }

        std::string msg_str(buffer, bytes_received);
        std::cout << "[SERVER] Received: " << msg_str << std::endl;
        
        if (msg_str == "quit") {
            break;
        }

        // send(socket, buffer, length, flags): Transmits a message to another socket.
        send(client_socket, buffer, bytes_received, 0);
    }

    // 6. Close the sockets gracefully
    // close(fd): Closes the file descriptor, so that it no longer refers to any file and may be reused.
    close(client_socket);
    close(server_fd);

    return 0;
}
