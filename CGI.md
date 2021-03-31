### Subject requirements on CGI-PHP

- Execute CGI based on `.php` file extension
- You won't call CGI directly use the full path as `PATH_INFO`
- For chunked request, your server need to unchunk it and the CGI will expect `EOF` as end of the body
- For the output of CGI, if no `content_length` is returned from the CGI, `EOF` will mean the end of the returned data
- The program needs to call CGI with the `requested file` as first argument
- CGI should be run in the `correct directory` for relative path file access
- Needs to work with `php-sgi`
- Need to set a list of `meta variables`:
	- **AUTH_TYPE**
		- Identifies any mechanism used by the server to
   authenticate the user
		- Example: `$cfg['Servers'][$i]['auth_type'] = 'cookie';`
	- **CONTENT_LENGTH**
	- **CONTENT_TYPE**
	- **GATEWAY_INTERFACE**
	- **PATH_INFO**
	- **PATH_TRANSLATED**
	- **QUERY_STRING**
	- **REMOTE_ADDR**
	- **REMOTE_IDENT**
	- **REMOTE_USER**
	- **REQUEST_METHOD**
	- **REQUEST_URI**
	- **SCRIPT_NAME**
	- **SERVER_NAME**
	- **SERVER_PORT**
	- **SERVER_PROTOCOL**
	- **SERVER_SOFTWARE**


### What is CGI

- `Common Gateway Interface` (CGI) is an interface specification that enables web servers to execute an external program, typically to process user requests.

- Such programs are often written in a scripting language and are commonly referred to as `CGI scripts`, but they may include compiled programs.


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

### resources:

- [CGI wikipedia](https://en.wikipedia.org/wiki/Common_Gateway_Interface#Alternatives)
- [Difference between Static and Dynamic Web Pages](https://www.geeksforgeeks.org/difference-between-static-and-dynamic-web-pages/)
- [RFC 3875 - CGI](https://www.rfc-editor.org/rfc/pdfrfc/rfc3875.txt.pdf)
