# TCP Client-Server Socket Program

This project contains a simple, fully functional TCP client-server application written in C++ using POSIX sockets. The server echoes back any messages sent by the client, and both can be terminated gracefully.

## Files
- `server.cpp`: The TCP server that binds to a port, listens for connections, and echoes messages back.
- `client.cpp`: The TCP client that connects to the server and sends user-input messages.

## How to Compile

Open your terminal and compile both files using `g++`:

```bash
g++ server.cpp -o server
g++ client.cpp -o client
```

## How to Run

1. **Start the Server:** Open a terminal and run:
   ```bash
   ./server
   ```
   The server will start and wait for a connection on `localhost:8080`.

2. **Start the Client:** Open a *second* terminal window and run:
   ```bash
   ./client
   ```
   You should see `[SERVER] Client connected` in the server terminal, and `[CLIENT] Connected. Type message ('quit' to exit)` in the client terminal.

3. **Communicate:** Type any message in the client terminal and press Enter. The server will receive it and echo it back. 

4. **Exit gracefully:** Type `quit` in the client terminal. This will safely close the connection and terminate both the client and the server.

## Socket Programming Workflow

### Server Workflow
1. **`socket()`**: Creates an endpoint for communication. Uses `AF_INET` for IPv4 and `SOCK_STREAM` for reliable, connection-based byte streams (TCP).
2. **`bind()`**: Assigns the server's IP address (`127.0.0.1`) and port (`8080`) to the socket.
3. **`listen()`**: Marks the socket as a passive socket, ready to accept incoming connection requests.
4. **`accept()`**: Blocks and waits for a client to connect. Once connected, it extracts the first connection request on the queue and returns a new file descriptor specifically for communicating with that client.
5. **`recv()` / `send()` loop**: Continuously waits for data from the client (`recv`), prints it, and sends the exact same data back (`send`).
6. **`close()`**: Gracefully closes the client and server file descriptors once the "quit" command is received.

### Client Workflow
1. **`socket()`**: Creates an endpoint for communication, matching the server's configuration (IPv4, TCP).
2. **`connect()`**: Initiates a connection to the server's IP address and port.
3. **`send()` / `recv()` loop**: Takes user input via `std::cin`, sends it to the connected server (`send`), and waits for the server's echo response (`recv`).
4. **`close()`**: Closes the socket when the user inputs "quit", tearing down the connection gracefully.
