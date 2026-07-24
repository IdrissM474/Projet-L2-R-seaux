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
int main(int argc, char *argv[]){
    int socketfd = socket(PF_INET,SOCK_DGRAM,0);
    struct  hostent *serveur;
    if(argc<2){
        fprintf(stderr,"Usage : %s < nom_machine_serveur>\n",argv[0]);
        return 1 ;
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

    
   // Lire une chaine de caractère  et la mettre dasn b
    printf("Entrer une chaine (<= %d caractères) puis Entrées : \n",SIZE-1);
    if(fgets(buf,SIZE,stdin) ==NULL){
        fprintf((char *)buf,stderr,"Aucune entrer lue, \n");
        close(socketfd);
        return 1;
    }
    //Envoi de la chaine de caractère au serveur udp
    int a = sendto(socketfd, buf , strlen(buf),0,(struct sockaddr*)&serv_addr,(socklen_t)sizeof(serv_addr));
    if(a<0){
        perror("sendto");
        close(socketfd);
        return 1;
    }
    close(socketfd);
    return 0;

    
    
}
