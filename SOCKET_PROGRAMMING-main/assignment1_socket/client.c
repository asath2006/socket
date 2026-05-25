

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;
    char buffer[1024];


    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(client_fd < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Socket created successfully\n");

    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1",
              &server_addr.sin_addr);

   
    connect(client_fd,
           (struct sockaddr*)&server_addr,
           sizeof(server_addr));

    printf("Connected to server\n");

   
    strcpy(buffer, "Hello Server");

    send(client_fd, buffer, strlen(buffer), 0);

  
    recv(client_fd, buffer, sizeof(buffer), 0);

    printf("Server Reply: %s\n", buffer);

    close(client_fd);

    return 0;
}
