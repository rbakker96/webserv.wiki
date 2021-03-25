## int socket(int domain, int type, int protocol)

socket() creates an endpoint for communication and returns a file descriptor the refers to that endpoint.

### int domain: 
What type of addresses your socket can communicate with. (AF_INET for IPv4 and AF_INET6 for IPv6)

### int type: 
Specifies the communication semantics. (SOCK_STREAM or SOCK_DGRAM)

### int protocol: 
Specifies a particular protocol to be used with the socket. Normally only a single protocol exists to support a particular socket type within a given protocol family. (0 to choose the proper protocol for the given type)

### return value: 
On success, the socket descriptor is returned. On error, -1 is returned, and errno is set.

## int bind(int sockfd, struct sockaddr *my_addr, int addrlen)

When a socket is created, it exists in a name space, but has no address assigned to it. bind() assigns the address specified by address to the socket referred to by the file descriptor	sockfd.

### int sockfd: 
The file descriptor returned by socket().

### struct sockaddr *my_addr: 
A pointer to a struct sockaddr that contains information about your address, namely, port and IP address. The struct sockaddr_in is the same size as the struct sockaddr, so you can freely cast the pointer of sockaddr_in to sockaddr. We use the sockaddr_in for simplicity. It has 4 variables: sin_family (must be AF_INET), sin_port (port you want to use), sin_addr (IP address you want to use (INADDR_ANY to accept all connections to all IPs of the machine, you can also use inet_addr() to set it to a specific IP address), sin_zero (not mentioned by linux documentation, you can set it to zero if you want but it doesn’t do anything).

### int addrlen:
The size, in bytes, of the address structure pointed to by addr.

### return value:
On success, 0 is returned. On error, -1 is returned, and errno is set.

## int connect(int sockfd, struct sockaddr *serv_addr, int addrlen)

The connect() system call connects the socket referred to by the file descriptor sockfd to the address specified by addr. 

### int sockfd:
The file descriptor returned by socket().

### struct sockaddr *serv_addr:
A pointer to a struct sockaddr that contains the information about the destination port and IP address.

### int addrlen:
The size, in bytes, of the address structure pointed to by addr.

### return value:
If the connection succeeds, 0 is returned. On error, -1 is returned, and errno is set.

## int listen(int sockfd, int backlog)

listen() marks the socket referred to by sockfd as a passive socket, that is, a socket that will be used to accept incoming connection requests using accept().

### int sockfd:
The file descriptor returned by socket().

### int backlog:
The number of connections allowed on the incoming queue. Incoming connections are going to wait in this queue until you accept() them and this is the limit on how many can queue up. If a connection request arrives when the queue is full, the client may receive an error with an indication of ECONNREFUSED.

### return value:
On success, 0 is returned. On error, -1 is returned, and errno is set.

## int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen)

accept() extracts the first connection request on the queue of pending connections for the listening socket (sockfd), creates a new connected socket, and returns a new file descriptor referring to that socket. The newly created socket is not in the listening state. The original socket is unaffected by this call.

### int sockfd:
the listen()ing file descriptor returned by socket(). 

### struct sockaddr *addr:
A pointer to a struct sockaddr that contains the information about the destination port and IP address.

### socklen_t *addrlen:
The size, in bytes, of the structure pointed to by addr.

### return value:
On succes, the file descriptor for the accepted socket is returned. On error, -1 is returned, and errno is set.

## int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen)

accept() extracts the first connection request on the queue of pending connections for the listening socket (sockfd), creates a new connected socket, and returns a new file descriptor referring to that socket. The newly created socket is not in the listening state. The original socket is unaffected by this call.

### int sockfd:
the listen()ing file descriptor returned by socket(). 

### struct sockaddr *addr:
A pointer to a struct sockaddr that contains the information about the destination port and IP address.

### socklen_t *addrlen:
The size, in bytes, of the structure pointed to by addr.

### return value:
On succes, the file descriptor for the accepted socket is returned. On error, -1 is returned, and errno is set.

## ssize_t send(int sockfd, const void *buf, size_t len, int flags)

send() is used to transmit a message to another socket.

### int sockfd:
The socket descriptor you want to send data to. (for example the file descriptor you got with accept())

### const void *msg:
A pointer to the data you want to send.

### size_t len:
The length of that data in bytes.

### int flags:
There are a number of different flags you can use (check the manpage). If you set this argument to 0, it is equivalent to write().

### return value:
On success, the number of bytes sent is returned. On error, -1 is returned, and errno is set.
Sometimes, the value returned by send() doesn’t match the value in len. Then you have to send the rest of the string.

## ssize_t recv(int sockfd, void *buf, size_t len, int flags):

recv() is used to receive messages from a socket.

### int sockfd:
The socket descriptor to read from.

### void *buf:
The buffer to read the information into.

### size_t len: 
The maximum length of the buffer.

### int flags:
There are a number of different flags you can use (check the manpage). If you set this argument to 0, it is equivalent to read().

### return value:
On success, returns the number of bytes received. On error, -1 is returned, and errno is set.
When 0 is returned, the connection has closed.

## int select(int nfds, fd_set *restrict readfds, fd_set *restrict writefds, fd_set *restrict exceptfds, struct timeval *restrict timeout)

select() allows a program to monitor multiple file descriptors, waiting until one or more of the file descriptors become ‘ready’ for some class of I/O operation. A file descriptor is considered ready if it is possible to perform a corresponding I/O operation.

### int nfds:
This argument should be set to be the highest-numbered file descriptor in any of the three sets, plus 1. The indicated file descriptors in each set are checked, up to this limit.

### fd_set *restrict readfds:
The file descriptors in this set are watched to see if they are ready for reading. A file descriptor is ready for reading if a read operation will not block. After select() has returned, readfds will be cleared of all file descriptors except for those that are ready for reading.

### fd_set *restrict writefds:
The file descriptors in this set are watched to see if they are ready for writing. A file descriptor is ready for writing if a write operation will not block. Even if a file descriptor indicates as writable, a large write may still be block. After select() has returned, writefds will be cleared of all file descriptors except for those that are ready for writing. 

### fd_set *restrict exceptfds:
The file descriptors in this set are watched for ‘exceptional conditions’. After select() has returned, exceptfds will be cleared of all file desciptors except for those for which an exceptional condition has occurred.

### struct timeval *restrict timeout:
This struct specifies the interval that select() should block waiting for a file descriptor to become ready. The call will block until either: A file descriptor becomes ready, the call is interrupted by a signal handler, or the timeout expires.

### return value:
On success, the number of file descriptors contained in readfds, writefds, and exceptfds is returned. The return value may be 0 if the timeout expired before any file descriptors became ready. On error, -1 is returned, and errno is set.

## in_addr_t inet_addr(const char *cp)

inet_addr() converts the internet host address cp from IPv4 numbers-and-dots notation into binary data in network byte order. IF the input is invalid, INADDR_NONE (usually -1) is returned. The use of this function is problematic because -1 (255.255.255.255) is a valid address. WATCH OUT WHEN YOU USE THIS.

in_addr_t is equivalent to uint32_t

## int setsockopt(int sockfd, int level, int optname, const void *optval, socklen_t optlen)

setsockopt() lets you manipulate options for the socket referred to by the file descriptor sockfd. For a list of options, check the manpage.

## int getsockname(int socket, struct sockaddr *restrict addres, socklen_t *restrict address_len)

getsockname() Retrieves the locally-bound name of the specified socket, stores this address in the sockaddr structure pointed to by the address argument, and store the length of this address in the object pointed to by the address_len argument. It is often used to discover the port assigned to a socket after the socket has been implicitly bound to a port.

## int fcntl(int fd, int cmd, …)

fcntl() performs one of the operations on the open file descriptor fd. The operation is determined by cmd. The third argument is optional, and depends on cmd. There are a lot of different possibilities, check the manpage.