# Deadline Miss Detection

A real-time monitoring approach providing the deadline miss detection feature using RT-POSIX.

## Overview

The examples employes the following components:

1. A **timer** set to expire after a specified deadline.
2. A **monitor** that sets up the timer, links it to the handler triggered by the timer expiration signal, and the server implementing the real-time task.
3. A **server** thread that simulates a real-time task. If the server completes before the deadline, it deletes the timer. If the deadline expires before the server finishes, the timer triggers a watchdog handler.
4. A **watchdog handler** is triggered when the timer expires, detecting a deadline miss.

## Quickstart Guide

### Build

Compile the program using the provided Makefile:

```bash
make
```

This will generate the `deadline-miss-detection` executable.

### Run

Execute the program:

```bash
./deadline-miss-detection
```

### Clean

Remove the compiled executable:

```bash
make clean
```

## Expected Behavior

### Normal Execution (WCET < DEADLINE)

When the server completes within the deadline:

```
Server: task started!
Server: task completed!
```

### Deadline Miss (WCET > DEADLINE)

When the server exceeds the deadline, the watchdog triggers:

```
Server: task started!
Watchdog: server is late! DEADLINE MISS DETECTED
Server: task completed!
```

## Configuration

You can modify the behavior by changing these constants in `deadline-miss-detection.c`:

- `DEADLINE` - Maximum allowed time for task completion (default: 2 seconds)
- `WCET` - Worst-Case Execution Time simulated by the sleep function (default: 1 second)

**To test deadline miss detection**, set `WCET` to a value greater than `DEADLINE`:

```c
#define DEADLINE 2
#define WCET 3  // Will trigger deadline miss
```

Then recompile and run.
