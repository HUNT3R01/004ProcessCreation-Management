#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

//3. Inter-Process Communication Using pipes 
int main(void) {
    int fd[2];

    if (pipe(fd) == -1) {
        printf("pipe failed");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        printf("fork failed");
        return 1;
    }

    if (pid == 0) {
        close(fd[1]);

        char buff[100];
        ssize_t n = read(fd[0], buff, sizeof(buff) - 1);
        if (n < 0) {
            printf("read failed");
            return 1;
        }

        buff[n] = '\0';
        printf("Child Process: Received '%s'\n", buff);
        close(fd[0]);
    } else {
        close(fd[0]);

        const char *msg = "Hello from Parent";
        printf("Parent Process: Writing '%s'\n", msg);

        if (write(fd[1], msg, strlen(msg)) < 0) {
            printf("write failed");
            return 1;
        }

        close(fd[1]);
        wait(NULL);
    }

    return 0;
}