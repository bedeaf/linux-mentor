#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    int p[2];
    if (pipe(p) == -1) { perror("pipe"); return 1; }
    pid_t child = fork();
    if (child == -1) { perror("fork"); close(p[0]); close(p[1]); return 1; }
    if (child == 0) {
        close(p[0]);
        const char *message = "hello pipe";
        size_t sent = 0, length = strlen(message);
        while (sent < length) {
            ssize_t n = write(p[1], message + sent, length - sent);
            if (n == -1 && errno == EINTR) continue;
            if (n <= 0) _exit(1);
            sent += (size_t)n;
        }
        close(p[1]);
        _exit(0);
    }
    close(p[1]); /* Bunu açık tutarsak okuma EOF görmez. */
    char message[64] = {0};
    size_t used = 0;
    int result = 0;
    for (;;) {
        char chunk[3]; /* Mesaj sınırına güvenmeden küçük parçalar oku. */
        ssize_t n = read(p[0], chunk, sizeof chunk);
        if (n == -1 && errno == EINTR) continue;
        if (n == 0) break;
        if (n < 0 || used + (size_t)n >= sizeof message) { result = 1; break; }
        memcpy(message + used, chunk, (size_t)n);
        used += (size_t)n;
    }
    close(p[0]);
    int status;
    while (waitpid(child, &status, 0) == -1) {
        if (errno != EINTR) { perror("waitpid"); return 1; }
    }
    if (result || !WIFEXITED(status) || WEXITSTATUS(status)) return 1;
    printf("received=%s bytes=%zu eof=yes\n", message, used);
    return 0;
}
