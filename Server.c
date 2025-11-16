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

int main(int argc, char **argv) {

    int serverSock, clientSock;
    int recvStatus, sendStatus;
    int bindStatus, listenStatus;

    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);

    char recvBuffer[BUFFER_SIZE], sendBuffer[BUFFER_SIZE];
    pid_t childPID;

    /* Configure server address */
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_port        = htons(PORT);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    /* Create TCP socket */
    serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Bind socket to the port */
    bindStatus = bind(serverSock, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (bindStatus < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    /* Start listening for clients */
    listenStatus = listen(serverSock, BACKLOG);
    if (listenStatus < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d...\n", PORT);

    while (1) {

        /* Accept incoming client */
        clientSock = accept(serverSock, (struct sockaddr*)&clientAddr, &clientAddrLen);
        if (clientSock < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected: %s\n", inet_ntoa(clientAddr.sin_addr));

        /* Fork a new process for the connected client */
        childPID = fork();
        if (childPID < 0) {
            perror("Fork failed");
            close(clientSock);
            continue;
        }

        /* Child process handles communication */
        if (childPID == 0) {
            close(serverSock);

            while (1) {

                /* Receive data from client */
                memset(recvBuffer, 0, BUFFER_SIZE);
                recvStatus = recv(clientSock, recvBuffer, BUFFER_SIZE, 0);

                if (recvStatus <= 0) {
                    printf("Client disconnected.\n");
                    close(clientSock);
                    exit(0);
                }

                printf("Client: %s\n", recvBuffer);

                /* Simple UX improvement: send clear server response */
                printf("Enter reply: ");
                fgets(sendBuffer, BUFFER_SIZE, stdin);

                sendStatus = send(clientSock, sendBuffer, strlen(sendBuffer), 0);

                if (sendStatus < 0) {
                    perror("Send failed");
                    close(clientSock);
                    exit(0);
                }
            }
        }

        /* Parent process closes client socket and waits for others */
        close(clientSock);
    }

    return 0;
}
