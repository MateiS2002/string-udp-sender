# String UDP Sender

A small, experimental networking exercise that sends a command-line string from a C program to a Python UDP receiver on the same machine.

> [!NOTE]
> This project is intended for learning, not production use. The sender uses a fixed 100-byte buffer and deliberately keeps validation and error handling minimal. Only pass short, trusted messages (at most 98 bytes).

## Demo

![String UDP Sender demo](<assets/string-udp-sender-demo.gif>)

## What it demonstrates

- Creating and connecting an IPv4 UDP socket in C
- Sending a command-line argument as a UDP datagram
- Binding a UDP socket and receiving data in Python
- Converting a port to network byte order with `htons`
- Passing data between two local processes through `127.0.0.1:8888`

## Project structure

```text
.
├── assets/                
├── udp-receiver-py/
│   └── udp-receiver.py     # Python UDP receiver
├── CMakeLists.txt          # CMake build configuration
└── main.c                  # C UDP sender
```

## Requirements

- A C17-compatible compiler such as Clang or GCC
- Python 3
- CMake 4.3 or newer if you use the CMake build

## Build the sender

### With CMake

```sh
cmake -S . -B build
cmake --build build
```

The executable will be created as `build/string_UDP_sender`.

### Directly with a C compiler

```sh
cc -std=gnu17 -Wall -Wextra main.c -o string_UDP_sender
```

## Run the example

First, start the Python receiver in one terminal:

```sh
python3 udp-receiver-py/udp-receiver.py
```

Then send a short message from another terminal. If you built with CMake, run:

```sh
./build/string_UDP_sender "Hello over UDP!"
```

If you compiled directly, run:

```sh
./string_UDP_sender "Hello over UDP!"
```

The sender reports the message it sent, and the receiver prints the message it received.

## How it works

The C program creates an IPv4 datagram socket and connects it to `127.0.0.1` on port `8888`. For UDP, `connect` records the destination address; it does not establish a persistent connection like TCP. The message is copied into a local buffer, followed by a newline, and sent as one datagram.

The Python script binds to UDP port `8888`, waits for datagrams, decodes each one as UTF-8, and prints it. It continues listening until it is stopped with `Ctrl+C`.

## Intentional limitations

To keep the exercise focused on socket fundamentals, it does not yet include production-grade safeguards:

- The sender does not enforce the fixed buffer limit. Inputs longer than 98 bytes can overflow the buffer or remove its null terminator, causing undefined behavior.
- Socket send results and partial failure cases are not checked comprehensively.
- The destination address and port are hard-coded.
- The receiver assumes incoming data is valid UTF-8.
- UDP does not guarantee delivery, ordering, or duplicate protection.

These constraints are part of the experiment and make useful starting points for future practice.

## Possible next steps

- Reject or truncate messages that do not fit in the buffer
- Check the return value from `send`
- Accept the destination address and port as command-line arguments
- Add graceful shutdown and decode-error handling to the receiver
- Compare the same exercise using TCP
