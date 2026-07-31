#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define ADDRESS "127.0.0.1"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s <message>\n", argv[0]);
        return 0;
    }

    // Create a socket
    int sockfd; //this is the socket file descriptor
    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    if (sockfd < 0) {
        perror("Failed to create socket");
        return -1;
    }

    // Connect socket
    struct sockaddr_in serv_addr;
    bzero(&serv_addr,sizeof(serv_addr));
    serv_addr.sin_addr.s_addr = inet_addr(ADDRESS);
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_family = AF_INET;

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
         perror("Failed to connect to the socket");
        return -1;
    }

    printf("Sending message:\n");

    char str[100];
    memset(str,0,100);
    memcpy(str,argv[1],strlen(argv[1]));
    str[strlen(argv[1])] = '\n';

    send(sockfd, str, strlen(str), 0);

    printf("Sent message:\n%s\n", str);

    return 0;
}
