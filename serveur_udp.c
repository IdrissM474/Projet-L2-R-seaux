#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<netdb.h>
#include<stdlib.h>
#include<string.h> 
#define PORT 9600 
char buf[100];

int main(int argc , char *argv[]){
    int sockfd = socket(PF_INET,SOCK_DGRAM,0);

    struct sockaddr_in serv_addr;   
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    struct  sockaddr_in client_addr;
    socklen_t clientSize;
    int b = bind(sockfd,(struct  sockaddr*)&serv_addr , sizeof(serv_addr));
    if(b<0){
        printf("bind fail \n");
        exit(1);
    }
    else
    {
        printf("Bind success \n");
        
    }
    while (1)
    {
        memset(&buf,0,sizeof(buf));
        int rcfrom = recvfrom(sockfd,buf,sizeof(buf),0,(struct sockaddr*)&client_addr,sizeof(client_addr));
        printf("Message recu : %s\n",buf);
        
    }
    close(sockfd);
    return 0;  
    
}

