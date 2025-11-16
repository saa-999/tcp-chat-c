#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <strings.h>

#define PORT 4444
#define BACKLOG 10
#define BUFFER_SIZE 250

int main(int argc, char **argv) {

    int serverSock, clientSock;
    int recvStatus, sendStatus;
    int bindStatus, listenStatus;
    /*---- Preparing the address card ----*/
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    
    char recvBuffer[BUFFER_SIZE] , sendBuffer[BUFFER_SIZE];
    pid_t processID;
    /*---- Fill in the address information ----*/
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_port        = htons(PORT);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    /*---- Create a socket TCP ----*/
    serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }
    /*---- Connect socket in IPv4 & PORT ----*/
    bindStatus = bind(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    if (bindStatus == -1) {
        perror("Failed to bind socket");
        exit(EXIT_FAILURE);
    }
    /*---- Make the server listen ----*/
    listenStatus = listen(serverSock, BACKLOG);
    if (listenStatus == -1) {
        perror("Failed to listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is running and waiting for a client...\n");
   /*---- Accept the connection ----*/
    clientSock = accept(serverSock, (struct sockaddr *)&clientAddr, &clientAddrLen);
    if (clientSock < 0) {
        perror("Failed to accept client");
        exit(EXIT_FAILURE);
    }
    /*---- Create a process ----*/
    processID = fork();
    if (processID == -1) {
        perror("Failed to fork process");
        exit(EXIT_FAILURE);
    }
    
    if (processID == 0) {
        // Lock the server socket
        close(serverSock);

        while (1) {

            memset(recvBuffer, 0, sizeof(recvBuffer));

            recvStatus = recv(clientSock, recvBuffer, sizeof(recvBuffer), 0);

            if (recvStatus <= 0) {
                printf("Client disconnected or an error occurred.\n");
                break;
            }

            printf("Client: %s\n", recvBuffer);
        }

        close(clientSock);
        exit(0);
    }

    else {
        close(clientSock);

        while (1) {
           
            memset(sendBuffer, 0, sizeof(sendBuffer));
            printf("Enter message: ");
            fgets(sendBuffer, BUFFER_SIZE, stdin);

            sendStatus = send(clientSock, sendBuffer, strlen(sendBuffer), 0);

            if (sendStatus <= 0) {
                printf("Failed to send message or client closed the connection.\n");
                break;
            }

            printf("Message sent successfully.\n");
        }

    }
    close(serverSock);
    exit(0);

    return 0;
}
