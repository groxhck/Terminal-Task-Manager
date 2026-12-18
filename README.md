# Grox Task Manager

A lightweight terminal-based system monitor written in C for Linux.

This project was created to explore Linux internals, process management, memory usage, CPU time accounting, and direct interaction with the `/proc` filesystem.

## Features

- CPU utilization monitoring
- RAM usage monitoring
- Swap usage monitoring
- Automatic refresh every two seconds

## Requirements

- Linux
- GCC or another compatible C compiler
- Standard C library
- Mounted `/proc` filesystem

No external libraries are required.

## Compilation

```bash
gcc -Wall -Wextra -Wpedantic -g task.c -o task
```

## Usage

```bash
./task
```
Very Simple!

Press `Ctrl+C` to terminate the program.

## How it works

The program obtains system information directly from the Linux kernel through the procfs interface.

| File | Purpose |
|---|---|
| `/proc/stat` | CPU time accounting | Solved
| `/proc/meminfo` | Memory and swap statistics | 
| `/proc/[pid]/status` | Process information |

CPU utilization is calculated by comparing accumulated CPU time counters between consecutive readings.

Previous CPU counters are preserved using static variables.

## Project goals

- Understand Linux internals.
- Improve low-level C programming skills.
- Explore memory management and process monitoring.
- Minimize external dependencies.
- Build a simple and lightweight system monitor.

Early development.

This project is primarily educational. Accuracy, stability, and functionality are still being improved.

## Author

Grox

*EL PSY KONGROO.*
