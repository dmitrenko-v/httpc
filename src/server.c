#include "consts.h"
#include "request_processor.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);

    struct sockaddr_in sockaddr_server, sockaddr_client;

    sockaddr_server.sin_addr.s_addr = htonl(INADDR_ANY);
    sockaddr_server.sin_family = AF_INET;
    sockaddr_server.sin_port = htons(PORT);

    const int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd < 0) {
        perror("Socket file descriptor creation failed");
        return 1;
    }

    const int reuseaddr = 1;
    if (setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr))) {
        perror("Reuseaddr option setting failed");
        return 1;
    }

    if (bind(server_socket_fd, (struct sockaddr *)&sockaddr_server, sizeof(sockaddr_server)) < 0) {
        perror("Error binding to socket");
        return 1;
    }

    if (listen(server_socket_fd, 2) < -1) {
        perror("Error listenting on socket");
        return 1;
    }

    while (1) {
        socklen_t client_socket_len = sizeof(sockaddr_client);
        int client_socket_fd = accept(server_socket_fd, (struct sockaddr *)&sockaddr_client, &client_socket_len);

        if (client_socket_fd < 0) {
            perror("Error accepting client");
            return 1;
        }

        char buf[MAX_MESSAGE_SIZE] = {0};
        read(client_socket_fd, buf, MAX_MESSAGE_SIZE);

        const char *response = generate_response(buf);

        if (send(client_socket_fd, response, strlen(response), 0) < 0) {
            perror("Error sending");
            return 1;
        }

        close(client_socket_fd);
    }
    close(server_socket_fd);

    return 0;
}
