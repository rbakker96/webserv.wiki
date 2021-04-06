### Subject requirements on CGI-PHP

- Execute CGI based on `.php` file extension
- You won't call CGI directly use the full path as `PATH_INFO`
- For chunked request, your server need to unchunk it and the CGI will expect `EOF` as end of the body
- For the output of CGI, if no `content_length` is returned from the CGI, `EOF` will mean the end of the returned data
- The program needs to call CGI with the `requested file` as first argument
- CGI should be run in the `correct directory` for relative path file access
- Needs to work with `php-sgi`
- Need to set a list of `meta variables`: `AUTH_TYPE`, `CONTENT_LENGTH`, `CONTENT_TYPE`, `GATEWAY_INTERFACE`, `PATH_INFO`, `PATH_TRANSLATED`, `QUERY_STRING`, `REMOTE_ADDR`, `REMOTE_IDENT`, `REMOTE_USER`, `REQUEST_METHOD`, `REQUEST_URI`, `SCRIPT_NAME`, `SERVER_NAME`, `SERVER_PORT`, `SERVER_PROTOCOL`, `SERVER_SOFTWARE`

### What is CGI

- `Common Gateway Interface` (CGI) is an interface specification that enables web servers to execute an external program, typically to process user requests. Such programs are often written in a scripting language (such as `PERL`) and are commonly referred to as `CGI scripts`, but they may include compiled programs (such as `compiled C program`).

- CGI is a set of standards that define how information is exchanged between the web server and a custom script (also called CGI programs). The current version is CGI/1.1

- `CGI` allows an HTTP server and a CGI script to share responsibility for responding to client requests. The client request comprises a `Uniform Resource Identifier` (URI), a request method and various ancillary information about the request provided by the transport protocol.

- The CGI defines the abstract parameters, known as `meta-variables`, which describe a client’s request. Together with a concrete programmer interface this specifies a platform-independent interface between the script and the HTTP server.

- The `server` is responsible for managing connection, data transfer, transport and network issues related to the client request, whereas the `CGI script` handles the application issues, such as data access and document processing.

- The whole point of CGI scripting is to create `dynamic content`. Each time the script executes, the output should be different.

- **Summary: We need to set up the HTTP server in a way that whenever a file in a certain directory is requested, the file is not sent back. Instead, it is executed as a program, and produced output from the program is sent back to your browser to display.**

### CGI mechanism

- There is a subdirectory named `cgi-bin`. The server then understands that any file requested from the special `cgi-bin` directory should not simply be read and sent, but instead should be executed. **The output of the executed program is what it actually sent to the browser that requested the page.**

- The executable is generally either `a pure executable`, like the output of a C compiler, or it is a `PERL script`. PERL is an extremely popular language for CGI scripting.

- CGI files will have the extension as `.cgi`, though they can be a C++ executable.

### Difference between static and dynamic web pages

- CGI is needed to handle dynamic web pages

- `Static web pages`:
	- Written in languages such as HTML, JavaScript, CSS, etc.
	- When a server receives a request for a web page, then the server sends the response to the client without doing any additional process.
	- Pages will remain the same until someone changes it manually.

[![static-webpage](https://github.com/rbakker96/webserv/blob/main/images/static-webpage.png)](https://github.com/rbakker96/webserv/wiki/CGI)

- `Dynamic web pages`:
	- Written in languages such as CGI, AJAX, ASP, ASP.NET, etc.
	- Content of pages is different for different visitors.
	- Takes more time to load than the static web page.
	- Dynamic web pages are used where the information is changed frequently (eg, stock prices, weather info)

[![dynamic-webpage](https://github.com/rbakker96/webserv/blob/main/images/dynamic-webpage.png)](https://github.com/rbakker96/webserv/wiki/CGI)

- `PHP process`

[![php-process](https://github.com/rbakker96/webserv/blob/main/images/php-process.png)](https://github.com/rbakker96/webserv/wiki/CGI)

- `.php` files will activate php engine to process, which may or may not activate a database.

- .php files will stay on the server. The client is never supposed to see them, but only receives the digested HTML file.

### CGI is an outdated method

- CGI was the earliest common method available that allowed a Web page to be interactive. Although still in use, CGI is relatively inefficient compared to newer technologies and has largely been replaced by them.

- For each incoming HTTP request, a Web server creates a new CGI process for handling it and destroys the CGI process after the HTTP request has been handled.

- **Creating and destroying a process can consume much more CPU and memory than the actual work of generating the output of the process**, especially when the CGI program still needs to be interpreted by a virtual machine. For a high number of HTTP requests, the resulting workload can quickly overwhelm the Web server.

- There are modern `alternatives`, such as `FastCGI`, `SCGI`, `AJP`, which allow long-running application processes handling `more than one request` hosted externally to the Web server.
	- Each application process listens on a socket; the Web server handles an HTTP request and sends it via another protocol (FastCGI, SCGI or AJP) to the socket **only for dynamic content**, while static content are usually handled directly by the Web server.
	- This approach needs less application processes so consumes less memory than the Web server extension approach.
	- And unlike converting an application program to a Web server extension, FastCGI, SCGI, and AJP application programs remain independent of the Web server.

### Calling your CGI program

- The easiest way is to `type in the URL of the program into your web browser`.
	- The URL for your CGI program is a virtual path. The actual location of the script on the Web server depends on the configuration of the server software and the type of computer being used (the server decides).

- You can also start CGI programs from
	- a hypertext link (e.g. `<A HREF=EF="cgi-bin/test.pl"> Click here to run a CGI program</A>`)
	- a button on an HTML form
	- A server-side include

### NGINX configuration for PHP

- Many example NGINX configurations for PHP on the web advocate passing every URI ending in `.php` to the PHP interpreter. This presents a serious security issue on most PHP setups as it may allow arbitrary code execution by third parties.

> The problem section looks like this:

```shell
location ~* \.php$ {
    fastcgi_pass backend;
    # [...]
}
```

- Here, every request ending in `.php` will be passed to the FastCGI backend. The issue with this is that the default PHP configuration tries to guess which file you want to execute if the full path does not lead to an actual file on the filesystem.

### CGI script output

- CGI scripts must adhere to standard input and output mechanism (the Interface between browser and server)
- CGI script must send information back in the following format:
	- `The Output Header`
	- `A Blank Line` (must be there)
	- `The Output Data`

- `CGI output header`
	- A browser can accept input in a variety of forms, which can call different mechanisms to display the data
	- The output header of a CGI script must specify an output type to tell the server, and eventually browser how to proceed with the rest of the CGI output
	- 3 forms for header types
		- `content-type` (most popular)
		- `location`
		- `status`
	- Common content types
		- HTML: text/html
		- Text: text/plain
		- Gif: image/gif
		- JPEG: image/jpeg
		- Postscript: application/postscript
		- MPEG: video/mpeg

### HTTP header

- First line needs to be `content-type`
- Other important headers, which are used frequently in CGI programming
	- `Content-type`
	- `Expires: Date`
	- `Location: URL`
	- `Last-modified: Date`
	- `Content-length: N`
	- `Set-Cookies: String`

### CGI environment variables

- All the CGI programs have access to the following environment variables

### CGI processing

- When an HTTP server receives a request for a CGI script, the server communicates to the script the details of the request. The HTTP server and a CGI script communicate in four major ways:

- Environment variables The HTTP server uses environment variables to pass information about the request to the CGI script. Depending on the type of request, the environment variables may or may not contain all the information required by the script to function properly.
- The command line The command line is only used for isindex queries. Generally, isindex queries should not be used; since the command line is used directly, they present many potential security risks.
- Standard input For HTTP POST or PUT queries, the HTTP server communicates information to the CGI script via standard input. The amount of information written to standard input is stored in the CONTENT_LENGTH environment variable.
- Standard output A script returns its output on standard output. The output can be a document generated by the script, or instructions to the server for retrieving the desired output.

### Server-side scripting

- Server-side scripts are not accessible to users
- Users can't use the application when the user is disconnected from the server
- Client needs to make further requests over the network to the server, in order to show new information to the user
- Server-side scripts are completely processed by the servers instead of clients. When clients request a page containing server-side scripts, the applicable server processes the scripts and returns an HTML page to the client.

### How to run PHP scripts

- To run PHP files, they should be placed inside the web folder of a web server and then make a request to desired PHP file by typing its URL in the web browser
- If a file called `hello.php` is stored in the root folder, you can run that file by calling `http://localhost/hello.php`

### How does the built-in web server work?

- URI requests are served from the current working directory where PHP was started, unless the -t option is used to specify an explicit document root.
- **If a URI request does not specify a file, then either index.php or index.html in the given directory are returned.** If neither file exists, the lookup for index.php and index.html will be continued in the parent directory and so on until one is found or the document root has been reached.
- If an index.php or index.html is found, it is returned and $_SERVER['PATH_INFO'] is set to the trailing part of the URI. Otherwise a 404 response code is returned.

### Questions

- Do we need to have a default cgi_params file like Nginx fastcgi?
- How to run scripts that are written in different languages? -> only need to run .php scripts
- The config file should allow the user to place a php file into a specific location, and change the default cgi folder to another folder
- Need to think about what happens when a URI client does not specify a file
- Our browser needs to know when the client makes a request on the php file, instead of returning the file, we need to execute it and return the output to the client
- How to run php script with execve?

### resources:

- [CGI wikipedia](https://en.wikipedia.org/wiki/Common_Gateway_Interface#Alternatives)
- [Difference between Static and Dynamic Web Pages](https://www.geeksforgeeks.org/difference-between-static-and-dynamic-web-pages/)
- [RFC 3875 - CGI](https://www.rfc-editor.org/rfc/pdfrfc/rfc3875.txt.pdf)
- [How CGI scripting works](https://computer.howstuffworks.com/cgi.htm)
- [NGINX configuration for PHP](https://www.nginx.com/resources/wiki/start/topics/tutorials/config_pitfalls/)
- [C++ Web Programming](https://www.tutorialspoint.com/cplusplus/cpp_web_programming.htm)
- [Calling your CGI program](https://users.cs.cf.ac.uk/Dave.Marshall/PERL/node193.html)
- [CGI Script Output](https://users.cs.cf.ac.uk/Dave.Marshall/PERL/node195.html#SECTION002041000000000000000)
- [a C++ class library for writing CGI applications](https://www.gnu.org/software/cgicc/doc/index.html)
- [CGI code sample](http://www.csce.uark.edu/~sgauch/cgicode/)
