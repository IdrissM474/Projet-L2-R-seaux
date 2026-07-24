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
    
    //SOCKET
    int sockfd = socket(PF_INET,SOCK_STREAM,0);
    //création  serveur
    struct sockaddr_in serv_addr;
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    struct sockaddr_in client_addr;
    socklen_t clientSize ;
    //BIND
    int b = bind(sockfd,(struct sockaddr*)&serv_addr,sizeof(serv_addr));
    if (b<0)
    {
        perror("bind fail\n");
        close(sockfd);
        exit(1);
    }
    else{
        printf("Bind success\n");
    }
    //LISTEN
    int l = listen(sockfd,5);
    if(l <0){
        perror("listen fail\n");
        close(sockfd);
        exit(1);
    }
    else{
        printf("Listen success : Serveur en attente sur le port 9600\n");
    }
    //ACCEPT 
    
    while(1){
        clientSize = sizeof(client_addr);
        int newSocket = accept(sockfd,(struct sockaddr*)&client_addr, &clientSize);
       
        if(newSocket<0){
           perror("Accept fail");
           continue;
        }
        else{
            pid_t pid = fork(); //Permet de pouvoir traiter plusieur client indépendament des autres 
            if(pid<0){
                perror("fork");
                close(newSocket);
                continue;
            }
            else if(pid==0){
                close(sockfd);
                write(newSocket,"Connection Client",18);
                printf("Accept success\n");
                memset(&buf,0,sizeof(buf));
                int r = read(newSocket, buf, sizeof(buf)-1);
                
                while (r>0){
                    write(newSocket,"Message bien recu",17);
                    printf("Message recu : %s\n",buf);
                    if(r <0){
                        perror("read");
                    }
                    memset(&buf,0,sizeof(buf));
                    r = read(newSocket, buf, sizeof(buf)-1);
                    if(r==0){
                        printf("Déconnexion CLient\n");
                        break;
                    }
                }
                
            if(r <0){
                    perror("read");
                }
                
                exit(0);
            }
            else{
                close(newSocket);
                continue;
            }
        }
        
    }
    close(sockfd);
    return 0;  
    
}

