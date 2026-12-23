#define _DEFAULT_SOURCE
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void) {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a = {.sin_family = AF_INET, .sin_port = htons(5000), .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
    if (s < 0 || connect(s, (struct sockaddr *)&a, sizeof a) < 0) { perror("conexión"); return 1; }
    char line[1024], buf[1024];
    while (printf("> "), fflush(stdout), fgets(line, sizeof line, stdin)) {
        size_t len = strlen(line), got = 0;
        if (send(s, line, len, MSG_NOSIGNAL) < 0) break;
        while (got < len) {
            ssize_t n = recv(s, buf + got, len - got, 0);
            if (n <= 0) return 1;
            got += (size_t)n;
        }
        printf("Eco: %.*s", (int)got, buf);
    }
    close(s);
    return 0;
}
