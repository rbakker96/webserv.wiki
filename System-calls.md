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
