### What is CGI

- `Common Gateway Interface` (CGI) is an interface specification that enables web servers to execute an external program, typically to process user requests.

- Such programs are often written in a scripting language and are commonly referred to as `CGI scripts`, but they may include compiled programs.

- CGI was the earliest common method available that allowed a Web page to be interactive. Although still in use, CGI is relatively inefficient compared to newer technologies and has largely been replaced by them.

### PHP process

[![php-process](https://github.com/rbakker96/webserv/blob/main/images/php-process.png)](https://github.com/rbakker96/webserv/wiki/CGI)

- The client is never supposed to see the php file. The php file will stay on the server. The client will receive the digested HTNL file in the return.
