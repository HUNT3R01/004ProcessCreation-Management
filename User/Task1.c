#include <stdio.h>
#include <unistd.h>

//1. Creating a New Process
int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    } else if (pid == 0) {
        printf("Child Process: PID=%d, Parent PID=%d\n", getpid(), getppid());
        sleep(2);
    } else {
        printf("Parent Process: PID=%d \n", getpid());
        sleep(1);
    }

    return 0;
}