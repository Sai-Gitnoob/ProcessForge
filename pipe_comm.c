#include <stdio.h>
#include <unistd.h> //unix standard API (POSIX operating system API)(unistd.h provides declarations for system calls and interfaces such as fork(), pipe(), read(), write() and close().)
#include <string.h>
#include <sys/types.h>

int main() {
    int fd[2];
    pid_t pid;
    char buffer[100];
    // creating empty arrays to store data

    
    if (pipe(fd) == -1) {
        perror("Pipe creation failed");//fallback message
        return 1;
    }

    
    pid = fork(); 

    if (pid < 0) {
        perror("Fork failed");// fork failure fallback
        return 1;
    }

    if (pid == 0) {
        

        close(fd[1]);  

        read(fd[0], buffer, sizeof(buffer));

        printf("Child received message: %s\n", buffer);

        close(fd[0]);  
    }
    else {
        

        char message[] = "Hello from Parent Processs";

        close(fd[0]); 

        write(fd[1], message, strlen(message) + 1);

        close(fd[1]);  
    }

    return 0;
}

/*
Credits : I have used the following Linux documentation to learn about C pipelines and relevant 
Standard books and class notes:
https://tldp.org/LDP/lpg/node11.html
Book : THE DESIGN OF THE UNIX®
OPERATING SYSTEM
*/