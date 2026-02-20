#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    int shmid = shmget(IPC_PRIVATE, 1024, 0666 | IPC_CREAT);
    char *str = (char*) shmat(shmid, NULL, 0);
    pid_t pid = fork();

    if (pid > 0) {
        printf("Parent Process: Writing \"Shared Memory Example\"\n");
        strcpy(str, "Shared Memory Example");
        wait(NULL);
        shmdt(str);
        shmctl(shmid, IPC_RMID, NULL);

    } else if (pid == 0) {
        sleep(1);
        printf("Child Process: Read \"%s\"\n", str);
        shmdt(str);
        
    }

    return 0;
}