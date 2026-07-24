#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<netdb.h>
#include<stdlib.h>
#include<string.h> 

#define SIZE 100
#define PORT 9600 
char buf[SIZE];
char Ack[100];
int main(int argc, char *argv[]){
    //SOCKET
    int socketfd = socket(PF_INET,SOCK_STREAM,0);
    if(socketfd<0){
        perror("socket fail");
        close(socketfd);
        exit(1);
    }
    struct hostent *serveur;

    if(argc<2){
        fprintf(stderr,"Usage : %s < nom_machine_serveur>\n",argv[0]);
        close(socketfd);
        exit(1);
    }
    serveur = gethostbyname(argv[1]);
    if(serveur == NULL){
        fprintf(stderr,"gethostbyname : hote introuvable (%s)\n", argv[1]);
        close(socketfd);
        return 1;
    }
    struct  sockaddr_in serv_addr;
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    memcpy(&serv_addr.sin_addr,serveur->h_addr_list[0], serveur->h_length);

    //CONNECT
    int c = connect(socketfd, (struct  sockaddr*)&serv_addr , sizeof(serv_addr));
    if(c < 0){
        perror("connect fail\n");
        close(socketfd);
        exit(1);
    }
    else{
        int rep = read(socketfd,Ack,sizeof(Ack)-1);
        if(rep>0){
            printf("Réponse serveur : %s\n",Ack);
        }
        else if(rep<0){
            perror("Réponse Serveur fail");
        }
    }
    
    
    while(fgets(buf,SIZE,stdin) != NULL){
       

        //WRITE
        int w = write(socketfd,buf,strlen(buf));
        if(w<0){
            perror("Write fail");
            close(socketfd);
            return 1;
        }
        memset(&Ack,0,sizeof(Ack));
        int retour = read(socketfd,Ack,sizeof(Ack)-1);
        if(retour>0){
            printf("Acquitement recu : %s\n",Ack);
        }
        else if(retour<0){
            perror("Acquitement fail");

        }
    }
    
    close(socketfd);
    return 0;

    
    
}
