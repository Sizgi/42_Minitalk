# Minitalk - UNIX Signal-Based Communication

Minitalk is a small-scale data transmission system designed for the **42 Network** curriculum. The core objective of this project is to establish a reliable unidirectional communication pipeline between a client and a server process using only UNIX signals (`SIGUSR1` and `SIGUSR2`).

This repository contains my modular implementation, which handles precise bit-shifting operations, process verification, and synchronous acknowledgment loops (handshaking) without losing data bytes.

---

## 🛑 Disclaimer for 42 Students

This project is intended to be a learning exercise for 42 students. Please do not copy, fork, or reuse this code blindly to submit as your own. The aim of the project is to help you understand asynchronous process communication and signal reliability. If you are stuck, read through the logic below, profile your signal handlers, or discuss the synchronization loop with peers—but write your own code. Embrace the struggle and trust the process!

---

## 🚀 Installation & Setup

### Dependencies
* A Unix-like operating system (Linux or macOS)
* GNU `make`
* `cc` or `clang` compiler
* `libft` (automatically compiled via the root Makefile)[cite: 13, 14]

### One-Line Compilation
Clone the repository and compile both the client and server binaries cleanly:

```bash
git clone <your-repo-link> && cd minitalk && make
```
🏃‍♂️ Running the ProgramThe communication requires the server to be running first so it can generate and display its Process ID (PID). The client then targets that PID to transmit a string message.
1. Start the ServerRun the server executable in a terminal window:
```bash
./server
```
The server will initialize, set up its signal masks, and print its PID:
```bash
Plaintext
Server PID: 4242
```
2. Run the Client
In a separate terminal window, execute the client binary by passing the server's PID and the message string as arguments:
```bash
./client [SERVER_PID] "Your message goes here!"
```
Practical Example
```bash
./client 4242 "Hello from the client side! 🚀"
```
💡 Project Architecture & Implementation Details
My solution divides responsibilities across distinct executable components to guarantee strict compliance with 42 code standards and absolute maintainability: 

server_mini_talk.c
Spawns the central listening server. It registers a sigaction structure configured with the SA_SIGINFO flag to access the metadata of incoming signals (specifically the sender's PID). It pieces bits back into whole characters using a highly efficient static message buffer.

client_mini_talk.c
Implements the transmission client. It securely validates the target PID via a hardened custom mt_atoi parser and breaks string characters down into 8 individual bits, transmitting them sequentially via bit-shifting operations.

mini_talk.h & Makefile
Manages compiler flags (-Wall -Werror -Wextra), safe cross-compilation linking for the local libft archive, and internal header definitions.
⚡ Inter-Process Engineering & Solutions
1. Hardened Process Verification & Handshaking
⚠️ The Challenge: In UNIX environments, multiple background processes can send signals simultaneously. If a foreign process accidentally or maliciously sends a signal to the server or client mid-transmission, the binary sequence becomes corrupted, leading to scrambled output.

💡 My Solution: I designed cross-verification systems (signal_source_check on the server and pid_and_signal_check on the client). When the server catches a bit, it locks onto the client's PID. If a signal from a different PID arrives mid-transmission, the server rejects it and fires a termination signal back to that rogue process.
Every single bit transmission is explicitly acknowledged: the client sends a bit, waits via pause(), and only sends the next bit once the server responds with a confirmation signal. This bidirectional handshake guarantees zero packet loss.

2. No-Allocation High Capacity Buffering
⚠️ The Challenge: Dynamic memory allocations (malloc / realloc) inside asynchronous signal handlers are highly dangerous and prone to undefined behavior or memory leaks, yet the server must be able to receive massive textual strings.

💡 My Solution: The server internal character assembly loop utilizes a fixed static buffer block static char message[10000000]. This provides instant, heap-free data storage capable of holding massive amounts of incoming characters safely without entering dangerous memory-allocation zones inside the signal context.

3. Bitwise Signal Reconstruction
⚠️ The Challenge: UNIX signals carry no built-in data payload; they are simply binary events.

💡 My Solution: Characters are transmitted using bitwise operators[cite: 11, 16]. The client shifts the character byte bit-by-bit from left to right ((c >> i) & 1), converting 1 into SIGUSR1 and 0 into SIGUSR2. The server takes these events and reconstructs the character byte by bitwise OR-ing the incoming stream (a |= 1 << z).

🛠️ Compilation Commands
Compile the main mandatory executables:
```bash
make
```
Wipe intermediate compiled object files:
```bash
make clean
```
Perform a complete deep-clean (removes object targets, libft sub-binaries, and the executables):
```bash
make fclean
```
Recompile the entire project cleanly from scratch:
```bash
make re
```