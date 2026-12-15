# ProcessForge

## Process Creation and Inter-Process Communication (IPC) in C

**Project Domain:** Operating Systems / Linux Systems Programming
**Programming Language:** C
**Platform:** Linux
**Core Concepts:** Process Management, `fork()`, Unnamed Pipes, File Descriptors, IPC

---

## 1. Project Overview

ProcessForge is a foundational Linux systems programming project developed in C to understand process creation and Inter-Process Communication (IPC).

The project explores two fundamental operating system concepts:

1. **Process Creation using `fork()`** – Demonstrates how a parent process creates a child process and how both processes execute independently.
2. **Inter-Process Communication using Pipes** – Demonstrates how two related processes communicate by exchanging data through an unnamed pipe.

The project uses Linux/POSIX system calls to explore how processes interact with the operating system, manage file descriptors, and exchange information.

## 2. Project Objectives

- Understand how processes are created in Linux.
- Explore the parent-child relationship between processes.
- Understand the functionality of the `fork()` system call.
- Learn how unnamed pipes facilitate communication between processes.
- Understand file descriptors and their relationship with pipes.
- Explore the `read()`, `write()`, and `close()` system calls.
- Understand how data is transferred between processes using memory buffers.

## 3. Project Structure

The project consists of two independent C programs.

| File             | Description                                                  |
| ---------------- | ------------------------------------------------------------ |
| `process_fork.c` | Demonstrates process creation using `fork()`.                |
| `pipe_comm.c`    | Demonstrates parent-child communication using unnamed pipes. |

---

# PART 1: Process Creation Using fork()

## 4. Introduction to Process Creation

A process is an instance of a running program.

In Linux, the `fork()` system call is used to create a new process. The process that invokes `fork()` is called the parent process, while the newly created process is called the child process.

After successful execution of `fork()`, both processes continue executing from the instruction immediately following the `fork()` call.

The return value of `fork()` determines whether the executing process is the parent or child.

### Return Values of fork()

| Return Value     | Meaning                                                                             |
| ---------------- | ----------------------------------------------------------------------------------- |
| `-1`             | Process creation failed.                                                            |
| `0`              | Execution is occurring in the child process.                                        |
| Positive integer | Execution is occurring in the parent process. The value represents the child's PID. |

## 5. System Calls and Functions Used

| Function    | Purpose                                                 |
| ----------- | ------------------------------------------------------- |
| `fork()`    | Creates a new child process.                            |
| `getpid()`  | Returns the process ID of the calling process.          |
| `getppid()` | Returns the process ID of the calling process's parent. |

### Source Code: process_fork.c

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        printf("Fork failed.\\n");
        return 1;
    }
    else if (pid == 0) {
        // Child Process
        printf("Child Process: PID = %d, Parent PID = %d\\n",
               getpid(), getppid());
    }
    else {
        // Parent Process
        printf("Parent Process: PID = %d, Child PID = %d\\n",
               getpid(), pid);
    }

    return 0;
}
```

## 6. Working and Execution Flow

1. The program includes the required standard and system headers.
2. A variable of type `pid_t` is declared to store the return value of `fork()`.
3. The `fork()` system call creates a child process.
4. The program checks the return value:
   - If the value is negative, process creation has failed.
   - If the value is zero, the child process executes its respective block.
   - If the value is positive, the parent process executes its respective block.
5. Both processes display their respective process IDs.

### Important Observation

The execution order of the parent and child processes is not guaranteed.

The Linux scheduler determines which process gets CPU time first. Therefore, the output order can change between executions.

---

# PART 2: Inter-Process Communication Using Pipes

## 7. Introduction to Inter-Process Communication

Inter-Process Communication (IPC) refers to mechanisms that allow separate processes to exchange information.

Since processes generally have separate address spaces, they cannot directly access each other's ordinary local variables.

Linux provides several IPC mechanisms, including:

- Pipes
- Named Pipes (FIFOs)
- Shared Memory
- Message Queues
- Sockets
- Signals

This project implements communication using an **unnamed pipe**.

An unnamed pipe is a unidirectional communication channel that allows related processes, such as a parent and child, to exchange data.

## 8. Understanding Pipe File Descriptors

The `pipe()` system call creates a pipe and provides two file descriptors.

```c
int fd[2];
pipe(fd);
```

The integer array `fd` stores the file descriptors returned by the operating system.

| File Descriptor | Function               |
| --------------- | ---------------------- |
| `fd[0]`         | Read end of the pipe.  |
| `fd[1]`         | Write end of the pipe. |

The normal direction of data flow is:

**Write End → Pipe → Read End**

### Why is the pipe created before fork()?

The pipe is created before calling `fork()` so that the newly created child process inherits access to both pipe file descriptors.

After `fork()`, both parent and child have descriptors referring to the same underlying pipe.

This allows the parent to write information and the child to read that information.

## 9. System Calls and Functions Used

| Function   | Purpose                                                           |
| ---------- | ----------------------------------------------------------------- |
| `pipe()`   | Creates an unnamed pipe and initializes its two file descriptors. |
| `fork()`   | Creates a child process.                                          |
| `read()`   | Reads data from a file descriptor into a memory buffer.           |
| `write()`  | Writes data to a file descriptor.                                 |
| `close()`  | Closes an open file descriptor.                                   |
| `strlen()` | Calculates the length of a string, excluding the null terminator. |
| `sizeof()` | Determines the size in bytes of an object or array.               |
| `perror()` | Prints an error message associated with the current `errno`.      |

### Source Code: pipe_comm.c

```c
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

int main() {
    int fd[2];
    pid_t pid;
    char buffer[100];

    if (pipe(fd) == -1) {
        perror("Pipe creation failed");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) {

        // Child Process

        close(fd[1]);

        read(fd[0], buffer, sizeof(buffer));

        printf("Child received message: %s\\n", buffer);

        close(fd[0]);
    }
    else {

        // Parent Process

        char message[] = "Hello from Parent Processs";

        close(fd[0]);

        write(fd[1], message, strlen(message) + 1);

        close(fd[1]);
    }

    return 0;
}
```

## 10. Understanding the Code Step by Step

### Step 1: Header Files

The program includes the following header files:

| Header        | Purpose                                                                                                               |
| ------------- | --------------------------------------------------------------------------------------------------------------------- |
| `stdio.h`     | Provides standard input/output functions such as `printf()` and `perror()`.                                           |
| `unistd.h`    | Provides declarations for system calls and interfaces such as `pipe()`, `fork()`, `read()`, `write()`, and `close()`. |
| `string.h`    | Provides string manipulation functions such as `strlen()`.                                                            |
| `sys/types.h` | Defines system data types such as `pid_t`.                                                                            |

### Step 2: Variable Declaration

```c
int fd[2];
pid_t pid;
char buffer[100];
```

Three variables are declared:

**1. `fd[2]`**

An integer array containing two file descriptors:

- `fd[0]`: Read descriptor.
- `fd[1]`: Write descriptor.

**2. `pid`**

A variable of type `pid_t` that stores the return value of `fork()`.

**3. `buffer[100]`**

A character array that allocates 100 bytes of memory for receiving data from the pipe.

### Step 3: Creating the Pipe

```c
if (pipe(fd) == -1) {
    perror("Pipe creation failed");
    return 1;
}
```

The `pipe()` system call creates an unnamed pipe.

On successful execution, the operating system initializes both file descriptors in the `fd` array.

If the function returns `-1`, pipe creation has failed.

`perror()` displays the associated error information, and `return 1` terminates the program with a non-zero exit status.

### Step 4: Creating the Child Process

```c
pid = fork();

if (pid < 0) {
    perror("Fork failed");
    return 1;
}
```

The `fork()` system call creates a child process.

Both parent and child inherit access to the pipe descriptors.

The return value is stored in `pid`, allowing the program to distinguish between the parent and child processes.

### Step 5: Child Process — Receiving Data

```c
if (pid == 0) {

    close(fd[1]);

    read(fd[0], buffer, sizeof(buffer));

    printf("Child received message: %s\\n", buffer);

    close(fd[0]);
}
```

The child process performs the following operations:

1. **Close the write descriptor**

   `close(fd[1])` closes the unused write end in the child process.

2. **Read incoming data**

   `read(fd[0], buffer, sizeof(buffer))` receives data from the pipe and stores it in the buffer.

3. **Display the message**

   `printf()` displays the received message.

4. **Close the read descriptor**

   `close(fd[0])` releases the child's remaining pipe descriptor.

The child only needs the read end because it is receiving data from the parent.

### Step 6: Parent Process — Sending Data

```c
else {

    char message[] = "Hello from Parent Processs";

    close(fd[0]);

    write(fd[1], message, strlen(message) + 1);

    close(fd[1]);
}
```

The parent process performs the following operations:

1. **Declare the message**

   A character array stores the message that will be transmitted.

2. **Close the read descriptor**

   `close(fd[0])` closes the unused read end in the parent process.

3. **Write the message**

   `write()` transfers the message into the pipe through `fd[1]`.

4. **Close the write descriptor**

   `close(fd[1])` closes the parent's write end after the transmission.

The parent only needs the write end because it is sending information to the child.

---

# PART 3: Understanding Data Transmission

## 11. Why Are strlen() and sizeof() Used?

The `read()` and `write()` system calls operate on bytes.

They require the programmer to specify how many bytes should be transferred.

### Understanding strlen()

Consider:

```c
char message[] = "Hello";
```

The string is stored in memory as:

| Character | H | e | l | l | o | \0 |
| --------- | - | - | - | - | - | -- |
| Bytes     | 1 | 1 | 1 | 1 | 1 | 1  |

The string contains five visible characters and one null terminator.

```c
strlen(message)
```

Returns `5`, excluding the null terminator.

Therefore:

```c
strlen(message) + 1
```

Returns `6`, including the null terminator.

This is why the following statement is used:

```c
write(fd[1], message, strlen(message) + 1);
```

The null terminator is included so that the receiving process can interpret the received bytes as a valid C string.

Importantly, `write()` transfers bytes and does not automatically stop at the null terminator.

### Understanding sizeof()

Consider:

```c
char buffer[100];
```

This array allocates 100 bytes of memory.

```c
sizeof(buffer)
```

Returns `100`.

Therefore:

```c
read(fd[0], buffer, sizeof(buffer));
```

Allows `read()` to receive up to 100 bytes into the allocated buffer.

The important distinction is that `sizeof(buffer)` specifies the maximum number of bytes that can be received in this call. It does not guarantee that all 100 bytes will be received.

### Difference Between strlen() and sizeof()

| Function          | What it measures                                | Example |
| ----------------- | ----------------------------------------------- | ------- |
| `strlen(message)` | Characters before the null terminator           | 5       |
| `sizeof(message)` | Total array size, including the null terminator | 6       |
| `sizeof(buffer)`  | Total allocated array size                      | 100     |

Note: `sizeof()` returns the size of an array when applied directly to the array in its scope. When an array is passed to a function and becomes a pointer parameter, `sizeof()` measures the pointer instead.

## 12. Understanding read() and write() Return Values

Both functions return the number of bytes successfully transferred.

### write()

```c
ssize_t result = write(fd[1], message, strlen(message) + 1);
```

The return value indicates the number of bytes written.

A return value of `-1` indicates an error. A successful write can also transfer fewer bytes than requested, so robust programs should handle partial writes.

### read()

```c
ssize_t result = read(fd[0], buffer, sizeof(buffer));
```

The return value indicates the number of bytes actually received.

| Return Value     | Meaning                   |
| ---------------- | ------------------------- |
| Positive integer | Number of bytes received. |
| `0`              | End of File (EOF).        |
| `-1`             | An error occurred.        |

An important property of pipes is that they behave as byte streams. They do not inherently preserve application-level message boundaries.

The `read()` call may return fewer bytes than requested.

For robust string handling, the program should check the returned byte count and explicitly ensure that the received data is properly null-terminated before printing it as a string.

---

# PART 4: File Descriptor Management and Process Inheritance

## 13. File Descriptor Inheritance

One of the most important concepts demonstrated by this project is file descriptor inheritance.

When `fork()` executes successfully:

1. The child receives copies of the parent's file descriptor table entries.
2. The corresponding descriptors refer to the same underlying open pipe.
3. Both processes can access the pipe through their respective descriptors.

This is why the child can use `fd[0]` and the parent can use `fd[1]`.

### Why Close Unused File Descriptors?

The child closes its write descriptor, while the parent closes its read descriptor.

This is important for proper resource management and EOF detection.

For example, when all write-end descriptors referring to the pipe have been closed and buffered data has been consumed, a subsequent `read()` returns `0`, indicating EOF.

Keeping unnecessary write descriptors open can prevent the reader from observing EOF.

### Process Communication Flow

Parent Process:

1. Creates the pipe.
2. Creates the child process using `fork()`.
3. Closes its unused read descriptor.
4. Writes the message into the pipe.
5. Closes its write descriptor.

Child Process:

1. Inherits the pipe descriptors.
2. Closes its unused write descriptor.
3. Reads the incoming message.
4. Displays the received message.
5. Closes its read descriptor.

---

# PART 5: Compilation and Execution

## 14. Requirements

- Linux operating system or a Linux environment.
- GCC compiler.
- Terminal access.

### Check GCC Installation

```bash
gcc --version
```

If GCC is not installed on Ubuntu:

```bash
sudo apt update
sudo apt install build-essential
```

## 15. Compile and Run the Programs

### Program 1: Process Creation

Compile:

```bash
gcc process_fork.c -o process_fork
```

Execute:

```bash
./process_fork
```

### Program 2: Pipe Communication

Compile:

```bash
gcc pipe_comm.c -o pipe_comm
```

Execute:

```bash
./pipe_comm
```

## 16. Expected Output

### process_fork.c

Example output:

```text
Parent Process: PID = 1200, Child PID = 1201
Child Process: PID = 1201, Parent PID = 1200
```

The actual process IDs will differ between executions.

The order of the two output lines may also change depending on process scheduling.

### pipe_comm.c

Expected output:

```text
Child received message: Hello from Parent Processs
```

The parent sends the message through the pipe, and the child receives and displays it.

---

# PART 6: Limitations and Future Improvements

## 17. Current Implementation Limitations

The current implementation demonstrates basic process creation and one-way communication.

However, several improvements can make it more robust:

1. **Error Handling:** Checking the return values of `read()` and `write()` to handle errors and partial transfers.

2. **Process Synchronization:** Introducing `wait()` or `waitpid()` so that the parent explicitly waits for the child process to terminate.

3. **Buffer Management:** Ensuring that received data is properly null-terminated before treating it as a C string.

4. **Bidirectional Communication:** Implementation of the two unnamed pipes to enable communication in both directions.

5. **Multiple Processes:** Experimentation with creating multiple child processes and exchanging data.

PS - I kept the code base simple as i can so that its understandable and not too complex at first site.(would improve this later)

## 18. Future Scope

The project can be extended to explore additional Linux operating system concepts:

- Named Pipes (FIFOs).
- Process synchronization.
- Signals and signal handling.
- `exec()` family of functions.
- Zombie and orphan processes.
- Multithreading and synchronization.
- Shared memory and other IPC mechanisms.
- Socket programming.

---

# 19. Key Learning Outcomes

Through this project, the following concepts were explored:

- Process creation and parent-child relationships.
- Linux process identification using PIDs.
- Functionality and return values of `fork()`.
- Unnamed pipe creation using `pipe()`.
- File descriptor inheritance after process creation.
- Data transmission using `read()` and `write()`.
- File descriptor management using `close()`.
- String length versus allocated memory size.
- The role of null terminators in C strings.
- Basic resource management and process communication.

## 20. References and Learning Resources

The project was developed with the help of Linux documentation, standard operating systems textbooks, and course notes.

1. The Linux Programming Guide – Pipes:
   [https://tldp.org/LDP/lpg/node11.html](https://tldp.org/LDP/lpg/node11.html)

2. The Design of the UNIX Operating System – Maurice J. Bach.

3. Linux manual pages:

   - `man 2 fork`
   - `man 2 pipe`
   - `man 2 read`
   - `man 2 write`
   - `man 2 close`
   - `man 2 waitpid`

---

## Conclusion

ProcessForge demonstrates two fundamental operating system concepts through practical C programming: process creation and inter-process communication.

By implementing `fork()` and unnamed pipes, the project provides an introduction to how Linux manages processes, handles file descriptors, and facilitates communication between independent execution contexts.

It establishes a foundation for exploring more advanced systems programming concepts, including process synchronization, signals, multithreading, and other IPC mechanisms.

if (pipe(fd) == -1) {
perror("Pipe creation failed");//fallback message
return 1;
}

```
pid = fork(); 

if (pid < 0) {
    perror("Fork failed");// fork failure fallback
    return 1;
}
```
