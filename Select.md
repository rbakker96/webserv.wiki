The select() function gives you a way to simultaneously check multiple sockets to see if they have data waiting to be recv()'d, or if you can send() data to them without blocking, or if some exception has occurred.

There are some useful macros to make the use of select() easier:
* FD_SET(int fd, fd_set *set); -> adds a filedescriptor to the set
* FD_CLR(int fd, fd_set *set); -> remove a filedescriptor from the set
* FD_ISSET(int fd, fd_set *set); -> returns true if fd is in the set
* FD_ZERO(fd_set *set); -> clear all entries from the set

Linux’s select() can return “ready-to-read” and then not actually be ready to read, thus causing the subsequent read() call to block. You can work around this bug by setting O_NONBLOCK flag on the receiving socket so it errors with EWOULDBLOCK, then ignoring this error if it occurs. See the fcntl() reference page for more info on setting a socket to non-blocking.

It returns the number of file descriptors in the set on success, 0 if the timeout was reached, or -1 on error. Also, the sets are modified to show which sockets are ready. 