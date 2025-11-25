#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 4444
#define BACKLOG 10
#define BUFFER_SIZE 250

struct sockaddr_in Adrr(int port);
static void Die(char *Description);
static int Create_socket();
static void bindStatus(int sockfd, struct sockaddr_in serverAddr);
static void startListening(int sockfd);
static void Chat(int sockfd);

int main(int argc, char **argv) {
    int serverSock = Create_socket();
    struct sockaddr_in serverAddr = Adrr(PORT);
    
    bindStatus(serverSock, serverAddr);
    startListening(serverSock);
    Chat(serverSock);

    close(serverSock);
    return 0;
}
// Error checker
static void Die(char *Description){
    perror(Description);
    exit(EXIT_FAILURE);
}
// Fill in the network address
struct sockaddr_in Adrr(int port) {
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    return serverAddr;
}
// Create a socket
static int Create_socket(){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) Die("Socket creation failed");
    
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));  // So that the port can be reused
    
    return sockfd;
}
// Server announcement
static void bindStatus(int sockfd, struct sockaddr_in serverAddr){
    if (bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        Die("Bind failed");
    }
}
// Server mode for listening
static void startListening(int sockfd) {
    if (listen(sockfd, BACKLOG) < 0) {
        Die("Listen failed");
    }
    printf("Server listening on port %d...\n", PORT);
}
// Chat manager
static void Chat(int serverSock) {
    struct sockaddr_in ClientAddr;
    socklen_t addrLen = sizeof(ClientAddr);
    int clientSock;
    pid_t pid;

    while (1) {
        clientSock = accept(serverSock, (struct sockaddr *)&ClientAddr, &addrLen);  // Accept the connection
        if (clientSock < 0) {
            perror("Accept failed");
            continue;
        }

        pid = fork();
        
        if (pid < 0) {
            perror("Fork failed");
        }
        else if (pid == 0) { 
            close(serverSock);
            char recvBuffer[BUFFER_SIZE];
            char sendBuffer[BUFFER_SIZE];
            int recvStatus;

            while (1) {
                memset(recvBuffer, 0, BUFFER_SIZE);
                recvStatus = recv(clientSock, recvBuffer, BUFFER_SIZE, 0);
                if (recvStatus <= 0) {
                    break; 
                }
                recvBuffer[recvStatus] = '\0'; // Correcting the Null-terminate vulnerability
                printf("Client: %s\n", recvBuffer);

                printf("Reply: ");
                fgets(sendBuffer, BUFFER_SIZE, stdin);
                send(clientSock, sendBuffer, strlen(sendBuffer), 0);
            }
            close(clientSock);
            exit(0);
        }
        else {
            close(clientSock);
        }
    }
}