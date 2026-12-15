#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
int main() {
     pid_t pid; //signed integer data type used to represent Process IDs (PIDs), process group IDs, and session IDs in POSIX-compliant operating systems (like Linux and macOS).

    pid = fork(); // fork makes a exact copy of the current running process with same heap and stack memory

    if (pid < 0) {
        printf("Fork failed.\n");//error fallback -1
        return 1;
    }
    else if (pid == 0) {
        // Child Process
        printf("Child Process: PID = %d, Parent PID = %d\n",
               getpid(), getppid());//child process returns the value = 0 and ppid = the parent pid
    }
    else {
        // Parent Process
        printf("Parent Process: PID = %d, Child PID = %d\n",
               getpid(), pid); // parents get the child pid in return
    }

    return 0;
}