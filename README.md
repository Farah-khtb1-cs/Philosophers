# 🍽️ Philosophers

> A multithreaded simulation of the classic **Dining Philosophers Problem** built with C and pthreads.

## 📋 Table of Contents

- [Overview](#overview)
- [The Problem](#the-problem)
- [Features](#features)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
- [Usage](#usage)
- [Program Arguments](#program-arguments)
- [Implementation Details](#implementation-details)
- [Project Structure](#project-structure)
- [Algorithm](#algorithm)
- [Examples](#examples)
- [Memory Management](#memory-management)
- [Performance](#performance)

## 🎯 Overview

This project implements a solution to the **Dining Philosophers Problem**, a classic synchronization problem in computer science that illustrates the challenges of resource sharing in concurrent programming. The simulation uses POSIX threads (pthreads) and mutexes to prevent deadlocks and race conditions while maintaining optimal performance.

## 🧠 The Problem

The Dining Philosophers Problem involves `N` philosophers sitting around a circular table with `N` forks between them. Each philosopher alternates between three states:

- 🤔 **Thinking**: Philosopher contemplates life
- 🍽️ **Eating**: Philosopher consumes spaghetti (requires 2 forks)
- 😴 **Sleeping**: Philosopher rests after eating

The challenge is to design a solution where:
- Philosophers never starve
- No deadlocks occur
- Maximum concurrency is achieved
- Resource contention is minimized

## ✨ Features

- **Thread-Safe Implementation**: Uses mutexes to prevent race conditions
- **Deadlock Prevention**: Implements strategies to avoid circular waiting
- **Starvation Prevention**: Ensures all philosophers get fair access to resources
- **Configurable Parameters**: Customizable timing and philosopher count
- **Real-Time Monitoring**: Live status updates with precise timestamps
- **Memory Safe**: Proper cleanup and error handling
- **High Performance**: Optimized for minimal overhead
- **Scalable**: Supports up to 1000 philosophers

## 🔧 Prerequisites

- **Compiler**: GCC or any C99-compatible compiler
- **Operating System**: Linux/Unix-based system with pthread support
- **Make**: GNU Make utility

## 🚀 Installation

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd Philosophers
   ```

2. **Navigate to the source directory**:
   ```bash
   cd philo
   ```

3. **Compile the program**:
   ```bash
   make
   ```

4. **Clean build artifacts** (optional):
   ```bash
   make clean    # Remove object files
   make fclean   # Remove all generated files
   make re       # Rebuild from scratch
   ```

## 💡 Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

## 📖 Program Arguments

| Argument | Type | Description | Range |
|----------|------|-------------|-------|
| `number_of_philosophers` | Integer | Number of philosophers (and forks) | 1-1000 |
| `time_to_die` | Integer | Time (ms) before a philosopher dies if they haven't eaten | > 0 |
| `time_to_eat` | Integer | Time (ms) it takes for a philosopher to eat | > 0 |
| `time_to_sleep` | Integer | Time (ms) a philosopher spends sleeping | > 0 |
| `number_of_times_each_philosopher_must_eat` | Integer | Optional: Program stops when all philosophers have eaten this many times | > 0 |

## 🔍 Implementation Details

### Thread Management
- Each philosopher runs in a separate thread
- Main thread monitors for death conditions
- Proper thread synchronization using mutexes

### Mutex Strategy
- **Fork mutexes**: One mutex per fork to prevent concurrent access
- **Print mutex**: Ensures atomic output operations
- **Data mutex**: Protects shared data structures
- **Meal mutex**: Synchronizes meal counting operations

### Death Prevention
- Continuous monitoring thread checks philosopher status
- Tracks last meal time for each philosopher
- Terminates simulation immediately upon death detection

### Performance Optimizations
- Minimal mutex lock duration
- Efficient time calculations using microseconds
- Optimized sleep implementation to reduce CPU usage

## 📁 Project Structure

```
philo/
├── Makefile              # Build configuration
├── includes/
│   └── philo.h          # Header file with structures and function declarations
└── srcs/
    ├── main.c           # Program entry point and initialization
    ├── parsing.c        # Argument parsing and validation
    ├── validation.c     # Input validation functions
    ├── init.c           # Data structure initialization
    ├── simulation.c     # Main simulation logic
    ├── simulation_utils.c # Simulation helper functions
    ├── monitor.c        # Death and completion monitoring
    ├── utils.c          # Utility functions
    ├── time_utils.c     # Time management functions
    ├── print_utils.c    # Output formatting functions
    └── cleanup.c        # Memory and resource cleanup
```

## 🧮 Algorithm

### Fork Acquisition Strategy
1. **Ordered Locking**: Philosophers acquire forks in a consistent order to prevent deadlocks
2. **Atomic Operations**: Fork acquisition is atomic to prevent race conditions
3. **Timeout Mechanism**: Prevents indefinite waiting

### Simulation Flow
1. **Initialization**: Create philosophers, forks, and mutexes
2. **Thread Creation**: Spawn philosopher threads
3. **Monitoring**: Start death detection thread
4. **Execution**: Philosophers perform eat-sleep-think cycles
5. **Termination**: Clean shutdown when conditions are met
6. **Cleanup**: Proper resource deallocation

## 📚 Examples

### Basic Usage
```bash
# 5 philosophers, die after 800ms, eat for 200ms, sleep for 200ms
./philo 5 800 200 200

# Sample output:
# 0 1 has taken a fork
# 0 1 has taken a fork
# 0 1 is eating
# 0 3 has taken a fork
# 0 3 has taken a fork
# 0 3 is eating
# 200 1 is sleeping
# 200 3 is sleeping
# 200 2 has taken a fork
# 200 2 has taken a fork
# 200 2 is eating
```

### With Meal Limit
```bash
# Stop when each philosopher has eaten 3 times
./philo 4 410 200 200 3
```

### Edge Cases
```bash
# Single philosopher (should die)
./philo 1 800 200 200

# Large number of philosophers
./philo 200 800 200 200
```

## 🧹 Memory Management

- **Zero Memory Leaks**: All allocated resources are properly freed
- **Thread Safety**: Mutex cleanup prevents resource leaks
- **Error Handling**: Robust error handling with proper cleanup
- **Graceful Shutdown**: Clean termination of all threads

## ⚡ Performance

### Benchmarks
- **Minimal Latency**: Microsecond precision timing
- **Low Overhead**: Efficient mutex usage
- **Scalable**: Linear performance scaling with philosopher count
- **CPU Efficient**: Optimized sleep implementation

### Optimization Techniques
- Strategic mutex placement
- Minimal critical sections
- Efficient time calculations
- Reduced system calls

## 🐛 Error Handling

The program handles various error conditions:
- Invalid argument count or format
- Non-numeric arguments
- Out-of-range values
- Memory allocation failures
- Thread creation errors
- Mutex initialization failures

## 🤝 Contributing

This is an educational project implementing classic computer science concepts. The implementation follows 42 School's coding standards and best practices for systems programming.

## 📝 License

This project is part of the 42 School curriculum and is intended for educational purposes.

---

*Built with ❤️ using C and pthreads*
