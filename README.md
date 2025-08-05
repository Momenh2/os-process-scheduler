# Process Scheduler Simulator

A C-based operating system process scheduler simulator that implements Round Robin scheduling with memory management, process synchronization, and resource management.

## 🎯 Project Description

This project simulates a multi-process operating system environment with the following key features:

- **Round Robin Process Scheduling**: Implements time-sliced CPU scheduling
- **Memory Management**: Partitioned memory allocation for multiple processes
- **Process Synchronization**: Mutex-based synchronization for shared resources
- **File I/O Operations**: File reading and writing capabilities
- **Resource Management**: Management of user input/output and file access

## 🏗️ Architecture

### Core Components

1. **Process Control Block (PCB)**
   - Process ID, state, priority, program counter
   - Memory bounds (lower and upper)
   - Process state management

2. **Memory Management**
   - 60-word shared memory space
   - Partitioned allocation (20 words per process)
   - Variable name tracking and memory addressing

3. **Scheduling System**
   - Round Robin algorithm with configurable time quantum
   - Ready queue and blocked queue management
   - Process arrival time handling

4. **Synchronization Mechanisms**
   - Mutex for user input (`userInput`)
   - Mutex for user output (`userOutput`)
   - Mutex for file operations (`file`)

## 📁 Project Structure

```
OS/
├── OS3.c              # Main scheduler implementation
├── Program_1.txt      # Process 1 instructions
├── Program_2.txt      # Process 2 instructions
├── Program_3.txt      # Process 3 instructions
└── README.md          # This file
```

## 🚀 Features

### Process Management
- **Multi-process Environment**: Supports up to 3 concurrent processes
- **Process States**: Ready, Running, Blocked, Terminated
- **Memory Isolation**: Each process has dedicated memory partition
- **Variable Management**: Dynamic variable allocation and tracking

### Scheduling Algorithm
- **Round Robin**: Time-sliced CPU allocation
- **Configurable Time Quantum**: User-defined time slice duration
- **Arrival Time Support**: Processes can arrive at different times
- **Queue Management**: Ready and blocked queue implementations

### Synchronization
- **Mutex Implementation**: Binary semaphores for resource protection
- **Resource Protection**: Prevents race conditions on shared resources
- **Blocking Mechanism**: Processes block when resources are unavailable
- **Fair Resource Allocation**: FIFO queue for blocked processes

### Memory System
- **Partitioned Memory**: 60-word total, 20 words per process
- **Variable Tracking**: Name-to-address mapping
- **Data Types**: Supports both numeric and string data
- **Memory Visualization**: Real-time memory state display

### File Operations
- **File Reading**: Read data from files into process memory
- **File Writing**: Write process data to files
- **File-based I/O**: Processes can use files as input/output

## 💻 Supported Instructions

### Assignment Operations
- `assign <variable> input` - Get user input
- `assign <variable> <value>` - Direct assignment
- `assign <variable> readfile <filename>` - Read from file

### Output Operations
- `print <variable>` - Print variable value
- `printFromTo <start> <end>` - Print range of numbers

### File Operations
- `writeFile <filename> <data>` - Write data to file
- `readFile <filename> <variable>` - Read file into variable

### Synchronization
- `semWait <resource>` - Acquire resource (userInput/userOutput/file)
- `semSignal <resource>` - Release resource

## 🛠️ Compilation and Execution

### Prerequisites
- GCC compiler
- C standard library

### Compilation
```bash
gcc -o scheduler OS3.c
```

### Execution
```bash
./scheduler
```

### Runtime Input
1. **Time Quantum**: Enter the time slice duration
2. **Arrival Times**: Enter arrival time for each process (0-2)

## 📊 Example Program Files

### Program_1.txt
```
semWait userInput
assign a input
assign b input
semSignal userInput
semWait userOutput
printFromTo a b
semSignal userOutput
```
*Purpose: Gets two numbers from user and prints the range between them*

### Program_2.txt
```
semWait userInput
assign a input
assign b input
semSignal userInput
semWait file
writeFile a b
semSignal file
```
*Purpose: Gets two values and writes the second to a file named by the first*

### Program_3.txt
```
semWait userInput
assign a input
semSignal userInput
semWait file
assign b readfile a
semSignal file
semWait userOutput
print b
semSignal userOutput
```
*Purpose: Reads a filename, reads from that file, and prints the content*

## 🔍 Key Implementation Details

### Memory Layout
```
Memory: [P0: 0-19] | [P1: 20-39] | [P2: 40-59]
```

### Queue Management
- **Ready Queue**: FIFO queue for processes ready to execute
- **Blocked Queue**: FIFO queue for processes waiting for resources
- **Mutex Queues**: Individual queues for each mutex's blocked processes

### Process Execution Flow
1. Process arrives at specified time
2. Added to ready queue
3. Executes for time quantum or until blocked
4. If blocked, moved to blocked queue
5. If time quantum expires, moved to end of ready queue
6. Process terminates when all instructions complete

## 🎓 Learning Objectives

This project demonstrates:
- **Process Scheduling**: Round Robin algorithm implementation
- **Memory Management**: Partitioned memory allocation
- **Synchronization**: Mutex-based resource protection
- **Operating System Concepts**: PCB, queues, state management
- **Concurrent Programming**: Multi-process execution
- **Resource Management**: Shared resource coordination

## 🔧 Future Enhancements

- Priority-based scheduling
- Dynamic memory allocation
- More sophisticated synchronization primitives
- Process creation and termination
- Memory protection mechanisms
- Inter-process communication

## 📝 License

This project is created for educational purposes in Operating Systems coursework.

---

**Note**: This simulator provides a hands-on approach to understanding core operating system concepts including process scheduling, memory management, and synchronization mechanisms. 