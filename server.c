#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/my_socket"

int main() {
    int server_fd, client_fd;
    struct sockaddr_un addr;
    char buffer[1024];

    // create unix domain socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    // remove old socket file if exists
    unlink(SOCKET_PATH);

    // bind
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // listen
    listen(server_fd, 5);
    printf("Server listening...\n");

    // accept client
    client_fd = accept(server_fd, NULL, NULL);

    int n = read(client_fd, buffer, sizeof(buffer)-1);
    buffer[n] = '\0';

    printf("Received: %s\n", buffer);

    write(client_fd, "Hello from server", 17);

    close(client_fd);
    close(server_fd);

    unlink(SOCKET_PATH);
    return 0;
}
