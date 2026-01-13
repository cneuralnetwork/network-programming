#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define maxlines 4096
#define sport 3000
#define lqueue 8

int main(){
	int listenfd, connfd, n;
	socklen_t clilen;
	char buf[maxlines];
	struct sockaddr_in cliaddr,servaddr;
	listenfd=socket(AF_INET,SOCK_STREAM,0);
	servaddr.sin_family=AF_INET;
	servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
	servaddr.sin_port=htons(sport);
	bind(listenfd,(struct sockaddr *) &servaddr,sizeof(servaddr));
	listen(listenfd,lqueue);
	time_t now;
	time(&now);
	printf("%sServer started\nConnections should start coming now\n----\n", ctime(&now));
	while(1){
		clilen=sizeof(cliaddr);
		connfd=accept(listenfd,(struct sockaddr *) &cliaddr,&clilen);
		time(&now);
		printf("%sReceived request...\n", ctime(&now));
		while ((n=recv(connfd,buf,maxlines,0))>0){
			time(&now);
			printf("%sString received from and resent to client: ", ctime(&now));
			buf[n]='\0';
			puts(buf);
			send(connfd,buf,n,0);
		}
		if (n<0){
			perror("Error while reading");
			exit(1);
		}
		close(connfd);
	}
	close(listenfd);
}