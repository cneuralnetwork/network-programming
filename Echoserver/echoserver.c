#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
//#include <string.h> not being used 
#include <unistd.h>
#include <time.h>

#define maxlines 4096
#define sport 4000
#define lqueue 8



/*
 For bind fail address already in use error 
 which will occur if u exit the server without cleanup 
 which is handeled by signal.h 

 use following command to kill the process 
  sudo lsof -i :4000

  you'll see something like this 

  server  6824 aadityansha    3u  IPv4  52773      0t0  TCP *:4000 (LISTEN)

  now run the command
  sudo kill -9 6824
 
 and restart the server 
  
    */


int main(){
	int listenfd, connfd, n;
	socklen_t clilen;
	char buf[maxlines];
	struct sockaddr_in cliaddr,servaddr;
	listenfd=socket(AF_INET,SOCK_STREAM,0);
     if (listenfd < 0)
    {
        perror("Socket failed");
        EXIT_FAILURE;
    }
	servaddr.sin_family=AF_INET;
	servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
	servaddr.sin_port=htons(sport);

    int enable = 1;
if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int)) < 0) {
    perror("setsockopt(SO_REUSEADDR) failed");
}



    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Bind failed");
        EXIT_FAILURE;
    }	listen(listenfd,lqueue);
	time_t now;
	time(&now);
	printf("%sServer started\nConnections should start coming now\n----\n", ctime(&now));
	    printf("Provide your IP to the client \n");
    system("hostname -I");
    while(1){
		clilen=sizeof(cliaddr);
		connfd=accept(listenfd,(struct sockaddr *) &cliaddr,&clilen);
		time(&now);
		printf("%sReceived request...\n", ctime(&now));
		while ((n=recv(connfd,buf,maxlines,0))>0){
			time(&now);
			printf("%s String received from and resent to client: ", ctime(&now));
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
