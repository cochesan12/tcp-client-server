#define _DEFAULT_SOURCE
#include <arpa/inet.h>
#include <signal.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void) {
    int s = socket(AF_INET, SOCK_STREAM, 0), yes = 1;
    struct sockaddr_in a = {.sin_family = AF_INET, .sin_port = htons(5000), .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    if (s < 0 || bind(s, (struct sockaddr *)&a, sizeof a) < 0 || listen(s, 8) < 0) { perror("servidor"); return 1; }
    signal(SIGCHLD, SIG_IGN);
    puts("Escuchando en 127.0.0.1:5000");
    for (;;) {
        int c = accept(s, NULL, NULL);
        if (c < 0) continue;
        if (fork() == 0) {
            char buf[1024];
            ssize_t n;
            close(s);
            while ((n = recv(c, buf, sizeof buf, 0)) > 0) {
                printf("Cliente: %.*s", (int)n, buf);
                fflush(stdout);
                if (send(c, buf, (size_t)n, MSG_NOSIGNAL) < 0) break;
            }
            _exit(0);
        }
        close(c);
    }
}
