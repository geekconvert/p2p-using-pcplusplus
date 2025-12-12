#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define CHUNK_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_address;
    char buffer[CHUNK_SIZE];

    // 1. Create socket (IPv4, TCP)
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // 2. Define server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);

    // Replace with actual sender IP if needed
    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        return 1;
    }

    // 3. Connect to the sender/server
    if (connect(sock, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        return 1;
    }

    std::cout << "Connected to server. Receiving file...\n";

    // 4. Open output file
    std::ofstream file("received.txt", std::ios::binary);
    if (!file.is_open()) {
        perror("Failed to create output file");
        return 1;
    }

    // 5. Receive file in chunks
    int bytesReceived;
    while ((bytesReceived = recv(sock, buffer, CHUNK_SIZE, 0)) > 0) {
        file.write(buffer, bytesReceived);
    }

    std::cout << "File received successfully.\n";

    // 6. Cleanup
    close(sock);
    file.close();

    return 0;
}
