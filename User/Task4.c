#include <stdio.h>
#include <unistd.h>

//4. Creating Multiple Child Process
int main(){
    int ppid = getppid();
    printf("Parent Process: PID=%d \n", ppid);

    for(int i = 0; i < 3; i++){
        pid_t pid = fork();

        if(pid == 0){
        printf("Child Process: PID=%d, Parent PID=%d \n", getpid(), ppid);
        return 0; 
        }
    }

    for(int i = 0; i < 3; i++){
        wait(NULL);
    }

    return 0;
}   