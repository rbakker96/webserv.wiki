A socket is a way to speak to other programs using standard Unix file descriptors. When Unix programs do any sort of I/O, they do it by reading or writing to a file descriptor. A network connection is also a file.

**How do you get this file descriptor for network communication?**

You call the `socket()` function. It returns the socket descriptor, and you can communicate through it by using the `send()` and `recv()` function. Since a socket is a file descriptor, you can also use `write()` and `read()`. However, `send()` and `recv()` offer much greater control over your data transmission.

## Two types of internet sockets

There are more than two types of internet sockets, but two are the most important: `stream sockets`, and `datagram sockets`.

### Stream sockets (SOCK_STREAM)

- Stream sockets are reliable two-way connected communication streams. Items you put into the socket will arrive in order at the opposite end. They will also be error-free.

- Web browsers use HyperText Transfer Protocol (HTTP) which uses stream sockets to get pages. Stream sockets achieve this high level of data transmission quality, because they use the “Transmission Control Protocol” (TCP). TCP makes sure your data arrives sequentially and error-free.

### Datagram sockets (SOCK_DGRAM)

- If you send a datagram, it may arrive. It may arrive out of order. If it arrives, the data within the packet will be error-free.

- Datagram sockets don’t use TCP, they use the “User Datagram Protocol” (UDP).

- Datagram sockets are connectionless, because you don’t have to maintain an open connection like with stream sockets.

- Online multiplayer games, audio streaming, and video conferencing are examples of applications that use datagram sockets. UDP is used, because it’s fast. UDP is not keeping track if packages arrived or not.

### Data encapsulation

- An example: a packet is born, the packet is wrapped (“encapsulated”) in a header (and rarely a footer) by the first protocol (eg, the TFTP protocol), then the whole thing (TFTP header included) is encapsulated again by the next protocol (eg, UDP), then again by the next (IP), then again by the final protocol on the hardware (physical) layer (eg, Ethernet).

- When another computer receives the packet, the hardware strips the Ethernet header, the kernel strips the IP and UDP headers, the TFTP program strips the TFTP header, and it finally has the data.

### IPv4 & IPv6

- IPv4 has 32 bits and IPv6 has 128 bits. So the size difference between them is (2^96)

- Loopback address (the machine currently running):
	- IPv4: `::1`
	- IPv4: `127.0.0.1`

### Port numbers

- Stream sockets (TCP / UDP) uses bother `IP address` and `port number`.

- `Port number` is a 16-bit number that is the local address for the connection. They are used to differentiate between different services on the same computer.

### Byte order

- `Big endian`: Numbers are stored with the big end first. `b34f` is stored as `b3` and `4f`
- `Small endian`: Numbers are stored in reversed order. `b34f` is stored as `4f` and `b3`
- `Network Byte Order` is stored as `big-endian`
- Computers store numbers in `Host Byte Order`, which depends on the OS (Intel 80x86 machine is `little-endian`)
- Solution: Always convert the numbers to `Network Byte Order` before they go out on the wire, and convert them to `Host Byte Order` as they come in off the wire

### structs

- A socket descriptor is an `int` type
- Struct `addrinfo` is used to prep the socket address structures for subsequent use
- Struct `sockaddr` holds socket address information for many types of sockets, which can be casted to struct `sockaddr_in` to be used with IPv4

### blocking

- To `block` means to wait there until some data receives. If you don’t want a socket to be blocking, you have to make a call to `fcntl()`
