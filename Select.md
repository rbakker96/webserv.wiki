The select() function gives you a way to simultaneously check multiple sockets to see if they have data waiting to be recv()'d, or if you can send() data to them without blocking, or if some exception has occurred.

There are some useful macros to make the use of select() easier:
* FD_SET(int fd, fd_set *set); -> adds a filedescriptor to the set
* FD_CLR(int fd, fd_set *set); -> remove a filedescriptor from the set
* FD_ISSET(int fd, fd_set *set); -> returns true if fd is in the set
* FD_ZERO(fd_set *set); -> clear all entries from the set

Linux’s select() can return “ready-to-read” and then not actually be ready to read, thus causing the subsequent read() call to block. You can work around this bug by setting O_NONBLOCK flag on the receiving socket so it errors with EWOULDBLOCK, then ignoring this error if it occurs. See the fcntl() reference page for more info on setting a socket to non-blocking.

It returns the number of file descriptors in the set on success, 0 if the timeout was reached, or -1 on error. Also, the sets are modified to show which sockets are ready. 

Select law (Taken from the manpage select_tut(2)):
1. You should always try to use select without a timeout. The program should have nothing to do if there is no data available. Code that depends on timeouts is not usually portable and is difficult to debug.
2. The value nfds must be properly calculated for efficiency.
3. No file descriptor must be added to any set if you do not intend to check its result after the select() call, and respond appropriately.  See next rule.
4. After select() returns, all file descriptors in all sets should be checked to see if they are ready.
5. The functions read(2), recv(2), write(2), and send(2) do not necessarily read/write the full amount of data that you have requested. If they do read/write the full amount, it's because you have a low traffic load and a fast stream. This is not always going to be the case.  You should cope with the case of your functions managing to send or receive only a single byte.
6. Never read/write only in single bytes at a time unless you are really sure that you have a small amount of data to process. It is extremely inefficient not to read/write as much data as you can buffer each time.
7. Calls to read(2), recv(2), write(2), send(2), and select() can fail with the error EINTR, and calls to read(2), recv(2), write(2), and send(2) can fail with errno set to EAGAIN (EWOULDBLOCK). These results must be properly managed. If your program is not going to receive any signals, then it is unlikely you will get EINTR. If your program does not set nonblocking I/O, you will not get EAGAIN.
8. Never call read(2), recv(2), write(2), or send(2) with a buffer length of zero.
9. If the functions read(2), recv(2), write(2), and send(2) fail with errors other than those listed in 7., or one of the input functions returns 0, indicating end of file, then you should not pass that file descriptor to select() again. In the example below, I close the file descriptor immediately, and then set it to -1 to prevent it being included in a set.
10. The timeout value must be initialized with each new call toselect(), since some operating systems modify the structure. pselect() however does not modify its timeout structure.
11. Since select() modifies its file descriptor sets, if the call is being used in a loop, then the sets must be reinitialized before each call.