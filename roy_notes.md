# HTTP server

Barebone workings of a HTTP-server

The Open Systems Interconnection model (OSI model) is a conceptual model that characterizes and standardizes the communication functions of a telecommunication or computing system without regard to its underlying internal structure and technology.

To implement HTTP, we only care about 4th Layer: Transport Layer.
Transport Layer:
The Transport layer is primarily responsible for ensuring that data is transferred from one point to another reliably and without errors. For example, the Transport layer makes sure data are sent and received in the correct sequence.
The Transport layer provides flow control and error handling, and participates in solving problems concerned with the transmission and reception of packets. Common examples of Transport layer protocols are Transmission Control Protocol (TCP).

An RFC is authored by engineers and computer scientists in the form of a memorandum describing methods, behaviors, research, or innovations applicable to the working of the Internet and Internet-connected systems.

HTTP/1.1 →Initially it is RFC 2616 but later replaced by RFC 7230, RFC 7231, RFC 7232, RFC 7233, RFC 7234, RFC 7235. So, we need to read from RFC 7230 to RFC 7235 to implement basic workings of HTTP.



##Step 1: Creating a TCP server
![img.png](img/step1.png)

###1.1 Create the socket
A socket, server_fd, is created with the socket system call:

    int server_fd = socket(domain, type, protocol);

All the parameters as well as the return value are integers:
    
    domain
Communication domain in which the socket should be created. TCP needs AF_INET (IP).

    type
Type of service. TCP needs SOCK_STREAM (virtual circuit service).

    protocol
Since there’s only one form of virtual circuit service, there are no variations of the protocol, so the last argument, protocol, is zero.
```javascript
#include <sys/socket.h>
...
...
if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
{
perror(“cannot create socket”);
return 0;
}
```

###1.2 Identify the socket
When we talk about naming a socket, we are talking about assigning a transport address to the socket (a port number in IP networking). In sockets, this operation is called binding an address and the bind system call is used for this.
Instead of accepting, say, a port number as a parameter, it takes a sockaddr structure whose actual format is determined on the address family (type of network) you're using.

The system call for bind is:

    int bind(int socket, const struct sockaddr *address, socklen_t address_len);

    int socket
Created with the socket system call

    const struct sockaddr *address
For IP networking, we use struct sockaddr_in, which is defined in the header netinet/in.h. This structure defines:
```javascript
struct sockaddr_in
{
__uint8_t         sin_len;
sa_family_t       sin_family;
in_port_t         sin_port;
struct in_addr    sin_addr;
char              sin_zero[8];
};
```

Before calling bind, we need to fill out this structure. The three key parts we need to set are:
#####sin_family
The address family we used when we set up the socket. In our case, it’s AF_INET.
#####sin_port
If you’re a server, you’ll generally pick a specific number since clients will need to know a port number to connect to.
#####sind_addr
Since the address structure may differ based on the type of transport used, the third parameter specifies the length of that structure. This is simply sizeof(struct sockaddr_in)

The code to bind a socket looks like this:
```javascript
#include <sys/socket.h>
…
struct sockaddr_in address;
const int PORT = 8080; //Where the clients can reach at
/* htonl converts a long integer (e.g. address) to a network representation */
/* htons converts a short integer (e.g. port) to a network representation */
memset((char *)&address, 0, sizeof(address));
address.sin_family = AF_INET;
address.sin_addr.s_addr = htonl(INADDR_ANY);
address.sin_port = htons(PORT);
if (bind(server_fd,(struct sockaddr *)&address,sizeof(address)) < 0)
{
perror(“bind failed”);
return 0;
}
```

###1.3 On the server, wait for an incoming connection
Before a client can connect to a server, the server should have a socket that is prepared to accept the connections. The listen system call tells a socket that it should be capable of accepting incoming connections:
    
    #include <sys/socket.h>
    int listen(int socket, int backlog);

The second parameter, backlog, defines the maximum number of pending connections that can be queued up before connections are refused.

By default, socket operations are synchronous, or blocking, and accept will block until a connection is present on the queue.
The syntax of accept is:

    #include <sys/socket.h>
    int accept(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len);






###1.4 Send and receive messages

###1.5 Close the socket






##Step 2: Teaching the HTTP protocol to our TCP server
![img.png](img/step2.png)