#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <strings.h>

// const 
#define PORT 4444

#define BUFFER_SIZE 250
int main(){
    int sock , con; 
    int recvStatus, sendStatus;
    pid_t ID;
    // BUFFER CONST 250
    char recvBuffur[BUFFER_SIZE] , sendBuffer[BUFFER_SIZE];

    
    // struct  addrss
    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
   
    sock = socket(AF_INET , SOCK_STREAM , 0);
    if(sock == -1){
        perror("[!] Failed create");
        exit(EXIT_FAILURE);
    }

    con = connect(sock, (struct sockaddr *)&addr , sizeof(addr));
    if(con == -1){
        perror("[!] Failed connect ");
        exit(EXIT_FAILURE);
    }
    printf("[+] connect wthe server \n");

    ID = fork();
    if(ID == -1){
        perror("[!] Failed to fork process");
        exit(EXIT_FAILURE);
    }

    if(ID == 0){
        while (1)
        {
            memset(&sendBuffer,0,BUFFER_SIZE);
            printf("\n type Message her: ");
            fgets(sendBuffer,BUFFER_SIZE,stdin);
            sendStatus = send(sock,sendBuffer,BUFFER_SIZE,0);
            if(sendStatus == -1){
                perror("Failed to send message or client closed the connection.");
                exit(EXIT_FAILURE);
            }
            printf("Message sent successfully");
        }
    }
    else{

        while (1)
        {
          memset(&recvBuffur,0,BUFFER_SIZE);
          recvStatus = recv(sock,recvBuffur,BUFFER_SIZE,0);
          if(recvStatus == -1){
            perror("Failed to send message or client closed the connection.");
            exit(EXIT_FAILURE);
          }
          printf("Server : %s",recvBuffur);
        
        }
        

    }
    close(sock);
    exit(0);
    return 0 ;
}