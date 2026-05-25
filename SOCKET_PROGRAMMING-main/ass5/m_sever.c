
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void *handle_client(void *socket_desc) {

    int client_sock = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];
    recv(client_sock, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);
    close(client_sock);

    free(socket_desc);

    return NULL;
}

int main() {

    int server_fd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    pthread_t thread_id;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_fd,
         (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    listen(server_fd, 10);

    printf("Server Waiting for Clients...\n");

    while (1) {

        client_sock = accept(server_fd,
                            (struct sockaddr *)&client_addr,
                            &addr_len);

        printf("Client Connected: %s\n",
               inet_ntoa(client_addr.sin_addr));
        int *new_sock = malloc(sizeof(int));
        *new_sock = client_sock;
        pthread_create(&thread_id,
                       NULL,
                       handle_client,
                       (void *)new_sock);
        pthread_detach(thread_id);
    }

    close(server_fd);

    return 0;
}
