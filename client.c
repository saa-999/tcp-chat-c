#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 4444
#define BUFFER_SIZE 250

int main(int argc, char **argv) {

    int clientSock;
    int connectStatus;
    int recvStatus, sendStatus;

    struct sockaddr_in serverAddr;
    char sendBuffer[BUFFER_SIZE], recvBuffer[BUFFER_SIZE];

    /* Configure server address */
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_port        = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    /* Create TCP socket */
    clientSock = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Connect to server */
    connectStatus = connect(clientSock, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (connectStatus < 0) {
        perror("Connection failed");
        close(clientSock);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server.\n");

    while (1) {

        /* Send user message */
        printf("You: ");
        fgets(sendBuffer, BUFFER_SIZE, stdin);

        sendStatus = send(clientSock, sendBuffer, strlen(sendBuffer), 0);
        if (sendStatus < 0) {
            perror("Send failed");
            break;
        }

        /* Receive server response */
        memset(recvBuffer, 0, BUFFER_SIZE);
        recvStatus = recv(clientSock, recvBuffer, BUFFER_SIZE, 0);

        if (recvStatus <= 0) {
            printf("Server disconnected.\n");
            break;
        }

        printf("Server: %s\n", recvBuffer);
    }

    close(clientSock);
    exit(0);
    return 0;
}
