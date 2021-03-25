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
