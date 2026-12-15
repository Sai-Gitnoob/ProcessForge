# ProcessForge
### Linux Process Management & Inter-Process Communication in C

![Language](https://img.shields.io/badge/Language-C-blue)
![Platform](https://img.shields.io/badge/Platform-Linux-orange)
![Domain](https://img.shields.io/badge/Domain-Operating%20Systems-purple)
![Concept](https://img.shields.io/badge/Concept-IPC-green)

**ProcessForge** is a Linux systems programming project developed in C to explore process creation and Inter-Process Communication (IPC) using fundamental POSIX system calls.

The project demonstrates how Linux creates independent processes using `fork()` and how related processes communicate using unnamed pipes.

---

## Project Overview

This project explores two fundamental Operating System concepts:

**1. Process Creation (`fork()`)**
- Creating child processes using the `fork()` system call.
- Understanding parent-child process relationships.
- Identifying processes using PIDs.
- Exploring process execution and scheduling behavior.

**2. Inter-Process Communication (Pipes)**
- Creating unnamed pipes using `pipe()`.
- Understanding file descriptors and their inheritance after `fork()`.
- Transferring data between processes using `read()` and `write()`.
- Managing file descriptors using `close()`.

## Repository Structure

```text
ProcessForge/
│
├── process_fork.c    # Process creation using fork()
├── pipe_comm.c       # Parent-child communication using pipes
└── README.md         # Project documentation
```

## Technologies & Concepts

| Technology | Application |
|---|---|
| C | Core programming language |
| Linux | Development and execution environment |
| POSIX System Calls | Process and IPC operations |
| GCC | Compilation |

**System calls and functions explored:**

`fork()` · `pipe()` · `read()` · `write()` · `close()` · `getpid()` · `getppid()` · `strlen()` · `sizeof()`

---

## How It Works

### 1. Process Creation

The `process_fork.c` program uses `fork()` to create a child process.

The return value of `fork()` determines the executing process:

| Return Value | Description |
|---|---|
| `-1` | Process creation failed |
| `0` | Child process |
| Positive PID | Parent process |

Both processes display their respective process IDs using `getpid()` and `getppid()`.

### 2. Parent-Child Communication

The `pipe_comm.c` program implements one-way communication between a parent and child process.

**Communication flow:**

```text
       Parent Process
             |
          pipe(fd)
             |
          fork()
             |
       +-----+-----+
       |           |
     Parent      Child
       |           |
  Close fd[0]  Close fd[1]
       |           |
    write()      read()
       |           |
       +-- PIPE --+
                   |
             Display Message
```

The pipe uses two file descriptors:

- `fd[0]` – Read end.
- `fd[1]` – Write end.

The parent sends a message through the write descriptor, while the child receives it through the read descriptor.

Unused descriptors are closed in each process to support proper resource management and EOF detection.

---

## Getting Started

### Prerequisites

- Linux operating system (Ubuntu recommended).
- GCC compiler.
- Terminal access.

Check whether GCC is installed:

```bash
gcc --version
```

If GCC is not installed on Ubuntu:

```bash
sudo apt update
sudo apt install build-essential
```

### Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/ProcessForge.git
```

Navigate into the project directory:

```bash
cd ProcessForge
```

### Compile and Execute

**1. Process Creation**

Compile:

```bash
gcc process_fork.c -o process_fork
```

Run:

```bash
./process_fork
```

**2. Pipe Communication**

Compile:

```bash
gcc pipe_comm.c -o pipe_comm
```

Run:

```bash
./pipe_comm
```

---

## Sample Output

### Process Creation

```text
Parent Process: PID = 1200, Child PID = 1201
Child Process: PID = 1201, Parent PID = 1200
```

*Note: Process IDs and execution order vary between executions.*

### Pipe Communication

```text
Child received message: Hello from Parent Processs
```

---

## Key Learning Outcomes

Through this project, I explored:

- Process creation and process identification in Linux.
- Parent-child relationships and process execution.
- File descriptor inheritance after `fork()`.
- Unnamed pipes as an IPC mechanism.
- Data transmission using `read()` and `write()`.
- File descriptor management using `close()`.
- The difference between `strlen()` and `sizeof()`.
- Null terminators and memory buffer management.

## Limitations & Future Improvements

The current implementation focuses on basic process creation and one-way communication.

Potential improvements include:

- Implementing `wait()` and `waitpid()` for process synchronization.
- Adding error handling for `read()` and `write()`.
- Implementing bidirectional communication using two pipes.
- Exploring Named Pipes (FIFOs).
- Experimenting with multiple child processes.
- Exploring signals, `exec()`, and other IPC mechanisms.

## References

- [Linux Programming Guide – Pipes](https://tldp.org/LDP/lpg/node11.html)
- *The Design of the UNIX Operating System* – Maurice J. Bach.
- Linux Manual Pages: `fork(2)`, `pipe(2)`, `read(2)`, `write(2)`, `close(2)`.

---

## Author

**Sai Tukrul**

B.S. Applied AI and Data Science  
Indian Institute of Technology Jodhpur

---

*Built as part of my journey into Operating Systems, Linux internals, and Systems Programming.*
