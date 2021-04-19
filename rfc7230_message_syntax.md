### RFC 7230: Message Syntax and Routing

- **Uniform Resource Identifiers**
	- Uniform Resource Identifiers (URIs) are used throughout HTTP as the means for identifying resources. URI references are used to target requests, indicate redirects, and define relationships.
	- `http-URI = "http:" "//" authority path-abempty [ "?" query ] [ "#" fragment ]`
	- The origin server for an "http" URI is identified by the `authority component`, which includes a host identifier and optional TCP port
	- The `hierarchical path` component and `optional query` component serve as an identifier for a potential target resource within that origin server’s name space. The `optional fragment` component allows for indirect identification of a secondary resource, independent of the URI scheme
	- A sender MUST NOT generate an "http" URI with an `empty host identifier`. A recipient that processes such a URI reference MUST reject it as invalid.
	- If the host identifier is provided as an `IP address`, the origin server is the listener (if any) on the indicated TCP port at that IP address. If host is a `registered name`, the registered name is an indirect identifier for use with a name resolution service, such as DNS, to find an address for that origin server. If the port subcomponent is empty or not given, `TCP port 80` (the reserved port for WWW services) is the default.
	- Although HTTP is independent of the transport protocol, the "http" scheme is specific to `TCP-based` services because the name delegation process depends on TCP for establishing authority. 
	- For example, the following three URIs are equivalent:
		- `http://example.com:80/~smith/home.html`
		- `http://EXAMPLE.com/%7Esmith/home.html`
		- `http://EXAMPLE.com:/%7esmith/home.html`
	- Difference between URI and URL: **All URLs are URIs, but not all URIs are URLs**. More see the [link](https://danielmiessler.com/study/difference-between-uri-url/#:~:text=The%20terms%20%E2%80%9CURI%E2%80%9D%20and%20%E2%80%9C,as%20HTTPs%20%2C%20FTP%20%2C%20etc.)


- **Parse an HTTP message**: The normal procedure for parsing an HTTP message is to read the start-line into a structure, read each header field into a hash table by field name until the empty line, and then use the parsed data to determine if a message body is expected. If a message body has been indicated, then it is read as a stream until an amount of octets equal to the message body length is read or the connection is closed.

- **ASCII**: A recipient MUST parse an HTTP message as a sequence of octets in an encoding that is a superset of US-ASCII [USASCII]. (*NOT SURE IF WE NEED TO HANDLE IT*)

- **Whitespace between start-line & first header**:
	- A sender MUST NOT send whitespace between the start-line and the first header field.
	- A recipient that receives whitespace between the start-line and the first header field MUST either reject the message as invalid

- **HTTP message**: An HTTP message can be either a request from client to server or a response from server to client. Syntactically, the two types of message differ only in the start-line, which is either a request-line (for requests) or a status-line (for responses), and in the algorithm for determining the length of the message body
	- `start-line = request-line / status-line`

- **Request line**
	- A request-line begins with a method token, followed by a single space (SP), the request-target, another single space (SP), the protocol version, and ends with CRLF.
		- `request-line = method SP request-target SP HTTP-version CRLF`
	- **CRLF**:
		- The term CRLF refers to Carriage Return (ASCII 13, \r ) Line Feed (ASCII 10, \n ). For example: in Windows both a CR and LF are required to note the end of a line, whereas in Linux/UNIX a LF is only required. In the HTTP protocol, the CR-LF sequence is always used to terminate a line.
	- The **method token** indicates the request method to be performed on the target resource. The request method is `case-sensitive`.
	- **Parse the request line**: Recipients typically parse the request-line into its component parts by splitting on whitespace, since no whitespace is allowed in the three components. Unfortunately, some user agents fail to properly encode or exclude whitespace found in hypertext references, resulting in those disallowed characters being sent in a request-target.
	- **Invalid response code**:
		- Recipients of an invalid request-line SHOULD respond with either a `400` (Bad Request) error or a `301` (Moved Permanently) redirect with the request-target properly encoded.
		- A server that receives a method longer than any that it implements SHOULD respond with a `501` (Not Implemented) status code.
		- A server that receives a request-target longer than any URI it wishes to parse MUST respond with a `414` (URI Too Long) status code

- **Status line**
	- The first line of a response message is the status-line, consisting of the protocol version, a space (SP), the status code, another space, a possibly empty textual phrase describing the status code, and ending with CRLF.
		- `status-line = HTTP-version SP status-code SP reason-phrase CRLF`
	- The `status-code element` is a 3-digit integer code describing the result of the server’s attempt to understand and satisfy the client’s corresponding request.
	- The `reason-phrase element` exists for the sole purpose of providing a textual description associated with the numeric status code, mostly out of deference to earlier Internet application protocols that were more frequently used with interactive text clients.

- **Header fields**
	- Each header field consists of a case-insensitive field name followed by a colon (":"), optional leading whitespace, the field value, and optional trailing whitespace.
		- `header-field = field-name ":" OWS field-value OWS`
		- `OWS`: a sender SHOULD generate the optional whitespace as a single SP

- **Field order**
	- The order in which header fields with differing field names are received is not significant.
	- However, it is good practice to send header fields that contain control data first, such as Host on requests and Date on responses, so that implementations can decide when not to handle a message as early as possible.
	- **A server MUST NOT apply a request to the target resource until the entire request header section is received**, since later header fields might include conditionals, authentication credentials, or deliberately misleading duplicate header fields that would impact request processing.
	- **Duplicated header fields**: A sender MUST NOT generate multiple header fields with the same field name in a message unless either the entire field value for that header field is defined as a comma-separated list [i.e., #(values)] or the header field is a well-known exception, such as `Set-Cookie`

- **Field parsing**
	- Messages are parsed using a `generic algorithm`, independent of the individual header field names.
	- The contents within a given field value are not parsed until a later stage of message interpretation (usually after the message’s entire header section has been processed).
	- `No whitespace is allowed between the header field-name and colon`. A server MUST reject any received request message that contains whitespace between a header field-name and colon with a response code of `400` (Bad Request).
	- A field value might be preceded and/or followed by optional whitespace (OWS); a single SP preceding the field-value is preferred for consistent readability by humans.
	- `The field value does not include any leading or trailing whitespace`. OWS occurring before the first non-whitespace octet of the field value or after the last non-whitespace octet of the field value ought to be excluded by parsers when extracting the field value from a header field.

- **Field limits**
	- HTTP does not place a predefined limit on the length of each header field or on the length of the header section as a whole
	- A server that receives a request header field, or set of fields, larger than it wishes to process MUST respond with an appropriate 4xx (Client Error) status code.

- **Field value components**
	- A string of text is parsed as a single value if it is quoted using double-quote marks.
	- A sender SHOULD NOT generate a quoted-pair in a quoted-string except where necessary to quote DQUOTE and backslash octets occurring within that string.

- **Message body**
	- The message body is identical to the payload body unless a transfer coding has been applied.
	- The presence of a message body in a request is signaled by a `Content-Length` or `Transfer-Encoding` header field.
	- The presence of a message body in a response depends on both the `request method` to which it is responding and the `response status code`

- **Transfer-Encoding**
	- lists the transfer coding names corresponding to the sequence of transfer codings that have been (or will be) applied to the payload body in order to form the message body.
	- A sender MUST NOT apply chunked more than once to a message body (i.e., chunking an already chunked message is not allowed).
	- If any transfer coding other than chunked is applied to a request payload body, the sender MUST apply chunked as the final transfer coding to ensure that the message is properly framed.
		- `Transfer-Encoding: gzip, chunked`
	- A server MUST NOT send a Transfer-Encoding header field in any response with a status code of 1xx (Informational) or 204 (No Content). A server MUST NOT send a Transfer-Encoding header field in any 2xx (Successful) response to a CONNECT request
	- A server MUST NOT send a response containing Transfer-Encoding unless the corresponding request indicates HTTP/1.1 (or later).
	- A server that receives a request message with a transfer coding it does not understand SHOULD respond with `501` (Not Implemented).
	- **When receiving a chunked response, there's no Content-Length**: for the response to indicate its size. Instead, there's a Transfer-Encoding: chunked header that tells curl there's chunked data coming and then in the response body, the data comes in a series of "chunks". Every individual chunk starts with the size of that particular chunk (in hexadecimal), then a newline and then the contents of the chunk. This is repeated over and over until the end of the response, which is signalled with a zero sized chunk. The point of this response encoding is for the client to be able to figure out when the response has ended even though the server did not know the full size before it started to send it. This is usually the case when the response is dynamic and generated at the point when the request comes.

	- Example:
```shell
HTTP/1.1 200 OK
Content-Type: text/plain
Transfer-Encoding: chunked

7\r\n
Mozilla\r\n
9\r\n
Developer\r\n
7\r\n
Network\r\n
0\r\n
\r\n
```
	- Probably related to CGI request

- **Content-Length**
	- A sender MUST NOT send a Content-Length header field in any message that contains a Transfer-Encoding header field.
	- A user agent SHOULD send a Content-Length in a request message when no Transfer-Encoding is sent and the request method defines a meaning for an enclosed payload body. For example, a Content-Length header field is normally sent in a POST request even when the value is 0 (indicating an empty payload body).
	- A user agent SHOULD NOT send a Content-Length header field when the request message does not contain a payload body and the method semantics do not anticipate such a body.
	- A server MAY send a Content-Length header field in a response to a HEAD request
	- A server MUST NOT send Content-Length in such a response unless its field-value equals the decimal number of octets that would have been sent in the payload body of a response if the same request had used the GET method.
	- A server MAY send a Content-Length header field in a 304 (Not Modified) response to a conditional GET request
	- Aside from the cases defined above, in the absence of Transfer-Encoding, an origin server SHOULD send a Content-Length header field when the payload body size is known prior to sending the complete header section.
	- Any Content-Length field value greater than or equal to zero is valid.

- **Message Body Length**
	- Dive in later when working on Content-Length

- **Handling incomeplete messages**
	- A server that receives an incomplete request message, usually due to a canceled request or a triggered timeout exception, MAY send an error response prior to closing the connection.
	- A message body that uses the chunked transfer coding is incomplete if the zero-sized chunk that terminates the encoding has not been received.
	- A message that uses a valid Content-Length is incomplete if the size of the message body received (in octets) is less than the value given by Content-Length.

- **Chunked transfer codings**
	- Chunked enables content streams of unknown size to be transferred as a sequence of length-delimited buffers, which enables the sender to retain connection persistence and the recipient to know when it has received the entire message.
	- Dive in later when working on transfer-encoding

- **Request target**
	- There are four distinct `formats` for the request-target, depending on both the method being requested and whether the request is to a proxy: origin-form, absolute-form, authority-form, asterisk-form
	- `origin-form`: When making a request directly to an origin server, other than a CONNECT or server-wide OPTIONS request (as detailed below), a client MUST send only the absolute path and query components of the target URI as the request-target.
		- `origin-form = absolute-path [ "?" query ]`
	- If the target URI’s path component is empty, the client MUST send "/" as the path within the origin-form of request-target. - A Host header field is also sent
	- Example: `http://www.example.org/where?q=now`
```shell
GET /where?q=now HTTP/1.1
Host: www.example.org
```

- **Host**
	- Provides the host and port information from the target URI, enabling the origin server to distinguish among resources while servicing requests for multiple host names on a single IP address.
	- `Host = uri-host [ ":" port ]`
	- **A client MUST send a Host header field in all HTTP/1.1 request messages.**
	- Since the Host field-value is critical information for handling a request, a user agent SHOULD generate Host as the first header field following the request-line.
	- A server MUST respond with a 400 (Bad Request) status code to any HTTP/1.1 request message that
		- `lacks a Host header field`
		- and to any request message that `contains more than one Host header field`
		- or a Host header field with an `invalid field-value`.
