#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080  // Port number for communication
#define CHUNK_SIZE 1024  // Size of each chunk of file sent

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);

    // 1. Create a socket (IPv4, TCP)
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("Socket failed");
        return 1;
    }

    // 2. Bind the socket to the port and IP
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;  // Accept connections from any IP
    address.sin_port = htons(PORT);  // Host-to-network byte order

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        return 1;
    }

    // 3. Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        return 1;
    }

    std::cout << "Waiting for a connection on port " << PORT << "...\n";

    // 4. Accept a client connection
    client_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
    if (client_socket < 0) {
        perror("Accept failed");
        return 1;
    }

    std::cout << "Client connected. Sending file...\n";

    // 5. Open the file to be sent
    std::ifstream file("send.txt", std::ios::binary);
    if (!file.is_open()) {
        perror("File not found");
        return 1;
    }

    // 6. Read the file in chunks and send over socket
    char buffer[CHUNK_SIZE];
    while (!file.eof()) {
        file.read(buffer, CHUNK_SIZE);
        int bytesRead = file.gcount();
        send(client_socket, buffer, bytesRead, 0);  // Send the chunk
    }

    std::cout << "File sent successfully.\n";

    // 7. Cleanup
    close(client_socket);
    close(server_fd);
    file.close();

    return 0;
}
