#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>
#include <time.h>
#include <unistd.h>


#define maxlines 4096
#define sport 4000

int main(int argc, char* argv[]){
	int sockfd,n;
	struct sockaddr_in servaddr;
	char sendl[maxlines],recvl[maxlines];
	if (argc<2){
		perror("Usage: TCP <IP Address of the server and message ");
		exit(1);
	}
	if ((sockfd=socket(AF_INET,SOCK_STREAM,0))<0){
		perror("Problem in creating the socket");
		exit(2);
	}
	memset(&servaddr,0,sizeof(servaddr));
	servaddr.sin_family=AF_INET;
	servaddr.sin_addr.s_addr=inet_addr(argv[1]);
	servaddr.sin_port=htons(sport);
	if (connect(sockfd,(struct sockaddr *)& servaddr, sizeof(servaddr))<0){
		perror("Can't connect to server due to error");
		exit(3);
	}
        
	// printf("Enter your data to send -\n");
	    strcpy(sendl,argv[2]);
		send(sockfd,sendl,strlen(sendl),0);
		n=recv(sockfd, recvl, maxlines - 1, 0);
		if(n==0){
			perror("The server got terminated early.");
			exit(4);
		}
		recvl[n]='\0';
		time_t now;
		time(&now);
		printf("\n%sString received from server:",ctime(&now));
		fputs(recvl,stdout);
		// printf("Enter your data to send -\n");
	
	close(sockfd);
	exit(0);
}
