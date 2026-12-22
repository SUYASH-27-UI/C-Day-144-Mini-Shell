# C-Day-144-Mini-Shell
# C Day 144 – Mini Shell Command Interpreter

## Description
A basic command-line shell developed in C using POSIX process-management system calls.

## Features
- Accepts user commands.
- Executes external system commands.
- Supports changing directories using `cd`.
- Uses fork and execvp for process execution.
- Waits for child processes to complete.
- Exits using the `exit` command.

## Technologies
- C
- POSIX System Calls
- Process Management

## Compile
```bash
gcc mini_shell.c -o mini_shell
```

## Run
```bash
./mini_shell
```

## Platform
Linux, macOS, or a compatible POSIX environment.

## Learning Outcomes
Practiced process creation, command execution, system calls, and process synchronization.
