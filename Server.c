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
#define BLOCKLOG 10
#define BUFFER 250

int main(int argc , char **argv){

    
    int severSock , clientSock , recv_check , send_check , bind_check ,listen_check ; 

    // card  addrss server & Client 
    struct sockaddr_in addrs_server , addrs_client;
    socklen_t ClientLengthe;
    ClientLengthe = sizeof(addrs_client);
    // messge buffer
    char recvBuffer[BUFFER] , sendBuffer[BUFFER] ;
    pid_t cpid ;
    
    memset(&addrs_server , 0 , sizeof(addrs_server)); // Random memory zeroing
    addrs_server.sin_family = AF_INET; // Ipv4
    addrs_server.sin_port = htons(PORT); // port server 4444
    addrs_server.sin_addr.s_addr = htonl(INADDR_ANY); // 0.0.0.0
    
    severSock = socket(AF_INET , SOCK_STREAM , 0);
    if (severSock <0){
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    bind_check = bind(severSock , (struct sockaddr *)&addrs_server,sizeof(addrs_server));
    if(bind_check == -1){
        perror("There was a problem running the server");
        exit(EXIT_FAILURE);
    }
    

    listen_check = listen(severSock,BLOCKLOG);
    if(listen_check == -1){
        perror("There was a problem running the server");
         exit(EXIT_FAILURE);
    }
    printf("%s\n",".....server run.....");

    clientSock = accept(severSock,(struct sockaddr *)&addrs_client , &ClientLengthe);
    if(clientSock < 0){
        perror("Connection failed to Cilent");
        exit(EXIT_FAILURE);
    }

    cpid = fork();
    if (cpid == -1 ){
        perror("The server was unable to connect to the client");
        exit(EXIT_FAILURE);
    }

    if (cpid == 0){
        while (1)
        {
            // Read Message from user
            memset(&recvBuffer,0,sizeof(recvBuffer)); // Random memory zeroing
            recv_check = recv(clientSock,recvBuffer,sizeof(recvBuffer),0); // recv a message from user 
            // check recv 
            if(recv_check == -1){
              perror("An error occurred while receiving messages");
              exit(0);
              break;
            }
            printf("Messge from Client : %s \n", recvBuffer); // print a message
            if(recv_check == 0 ){
                printf("Client close chat ");
                exit(0); // close Chlid
                break;
            
            }
          
        }
    }
    else{
        while (1)
        {
            // send Message to usar
          memset(&sendBuffer , 0 ,sizeof(sendBuffer)); // Random memory zeroing
          printf("Enter your massge ...");
          fgets(sendBuffer,250,stdin);
          //send massge 
          send_check = send(clientSock,sendBuffer,strlen(sendBuffer) , 0);
          // Check error
          if(send_check == -1){
            perror("A problem occurred while sending");
              exit(0);// close 
            break;
          }
          printf("Massage send..\n");
         
        }
        
    }
    close(severSock);
    close(clientSock);
    exit(0);// close 
    return 0;
}