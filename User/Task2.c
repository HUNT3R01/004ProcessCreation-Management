#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

//2. Synchroninizing Parent and Child Process 
int main(){
    pid_t pid = fork();

    if(pid < 0){
        printf("fork failed");
        return 1;

    }else if(pid == 0){
        printf("Child Process: PID=%d, Parent PID=%d \n", getpid(), getppid());

    }else{
        waitpid(pid, NULL, 0);
        printf("Parent Process: Child has finished execution.\n");
    }

    return 0;
}