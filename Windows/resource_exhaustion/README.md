# Resource Exhaustion

### This is a Windows C++ program that simulates heavy system resource consumption. On each iteration of its main loop it:
- Enters a CPU-bound busy loop
- Spawns a new copy of itself as a child process
- Commits and touches N of memory (Default memory allocation is: `64ULL << 20 | 64 MB`). 

| Expression       | Memory |
|------------------|--------|
| `1ULL << 20`     | 1 MB   |
| `16ULL << 20`    | 16 MB  |
| `64ULL << 20`    | 64 MB  |
| `128ULL << 20`   | 128 MB |
| `256ULL << 20`   | 256 MB |
| `512ULL << 20`   | 512 MB |
| `1ULL << 30`     | 1 GB   |
| `2ULL << 30`     | 2 GB   |


## Warning
Each spawned child process independently repeats the same operations, causing process creation and memory consumption to grow exponentially. This continues until the process chain is terminated or available system resources become exhausted.

> **Warning:** This program is intentionally resource-destructive. It can rapidly exhaust available memory, heavily load CPU cores, and create excessive numbers of processes, potentially making the system unresponsive. Run only in isolated, resource-limited test environments.