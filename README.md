# CS304 Computer Networks Codes

This repository has a complete list of my Computer Network codes implementing all the core topics that were taught in the **CS304** Course.

Here's a list of topics that are implemented :

## 1. UNIX System Programming

- Process creation using `fork()`
- Process execution using `exec()`
- Parent and child processes
- Process IDs and process groups
- File descriptors
- I/O redirection using `dup2()`
- Blocking and non-blocking I/O
- Process synchronization using `wait()`

## 2. Inter-Process Communication (IPC)

- Anonymous Pipes
- Named Pipes (FIFO)
- `popen()`
- Message Queues
- Shared Memory
- Semaphores
- Signals and Signal Handling
- `sigaction()` and `sigqueue()`
- Signal-driven IPC

## 3. Multithreading and Synchronization

- POSIX Threads (Pthreads)
- Thread creation and joining
- Thread argument passing
- Mutexes
- Condition Variables
- Multithreaded Client-Server Communication

## 4. I/O Multiplexing

- `select()`
- `poll()`
- Multiple File Descriptor Monitoring
- Multiplexing Pipes, FIFOs, Sockets and Standard Input

## 5. Socket Programming

- BSD Sockets
- TCP Socket Programming
- UDP Socket Programming
- UNIX Domain Sockets (UDS)
- File Descriptor Passing (`SCM_RIGHTS`)
- Socket Handoff
- Full-Duplex Communication
- UDP Broadcasting
- Socket Options
- IP Address Conversion
- DNS Resolution
- HTTP Client Programming

## 6. Client-Server Architectures

- Iterative Server
- Concurrent Server
- Fork-based Server
- Thread-based Server
- Preforking Server
- Single Server Multiple Clients
- Single-Port Multiple Services
- Multi-Port Multiple Services
- Connection-Oriented and Connectionless Servers
- Echo Server
- Super Server (`inetd`)
- Proxy Server
- Mediator Server
- Facilitator Server
- Backup and Standby Servers
- Service Registration and Discovery
- Dynamic Port Allocation
- On-Demand Service Creation

## 7. Raw Sockets and Packet Analysis

- Raw Socket Programming
- Ethernet Frame Construction and Analysis
- IPv4 Header Construction and Parsing
- TCP and UDP Header Analysis
- Packet Sniffing
- Packet Filtering
- Packet Logging
- `libpcap`
- Network Interface Information using `ioctl()`
- Checksum Calculation
- Custom Transport Protocol Implementation

## 8. Remote Procedure Calls

- RPC
- ONC RPC
- `rpcgen`
- External Data Representation (XDR)
- Client and Server Stubs
- Custom RPC Implementation
- gRPC
- Protocol Buffers (Protobuf)
- Synchronous and Asynchronous gRPC
- Remote File Services

## 9. Network Programming Frameworks

- Adaptive Communication Environment (ACE)
- Reactor Pattern
- Acceptor and Connector Patterns
- Event-Driven Programming

## 10. Linux Device Drivers

- Linux Kernel Modules
- Hello World Kernel Module
- Character Device Drivers
- TickTock Device Driver
- LED Device Driver
- Kernel and User-Space Communication
- Device Driver Testing

## 11. Error Detection and Correction

- Hamming Code
- Parity Bits
- Single-Bit Error Detection and Location

## 12. Real-World Application Scenarios

- NITW News
- NITW Tourism
- Railway Station Management
- Fuel Station Management and Billing
- Pizza Delivery System
- Coding Contest and Code Evaluation
- Group Chat and Two-Way Chat
- Data Centers
- Remote File Management
- File Transfer
- Service Observer
- Client Connection Failover

## 13. Additional Topics

- FCFS Scheduling
- CMake and Makefiles
- IPC-based Arithmetic Services
- Networked Process Coordination
