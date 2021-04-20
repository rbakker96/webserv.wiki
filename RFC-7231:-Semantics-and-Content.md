## **HTTP semantics include**
- the intentions defined by each request method (`GET`, `HEAD`, `POST`, `PUT`, `DELETE`, `CONNECT`, `OPeTIONS`, `TRACE`)
- extensions to those semantics that might be described in request header fields (`Accept-Charset`, `Accept-Language`, `Referrer`, `User-Agent`)
- the meaning of status codes to indicate a machine-readable response (`Informational 1xx`, `Successful 2xx`, `Redirection 3xx`, `Client Error 4xx`, `Server Error 5xx`)
- and the meaning of other control data and resource metadata that might be given in response header fields (`Location`, `Retry-After`, `Allow`, `Server`)

## **Resources**
- The target of an HTTP request is called a `resource`.  HTTP does not limit the nature of a resource; it merely defines an interface that might be used to interact with resources. Each resource is identified by a Uniform Resource Identifier (URI)
- One design goal of HTTP is to **separate resource identification from request semantics**, which is made possible by vesting the request semantics in the request method and a few request-modifying header fields.
- If there is a conflict between the method semantics and any semantic implied by the URI itself, **the method semantics take precedence**.

## **Pepresentation**
- For the purposes of HTTP, a "representation" is information that is intended to **reflect a past, current, or desired state of a given resource**, in a format that can be readily communicated via the protocol, and that consists of a set of representation metadata and a potentially unbounded stream of representation data.
- An origin server might be provided with, or be capable of generating, multiple representations that are each intended to reflect the current state of a target resource.
- **When a message includes a payload body**, the representation header fields describe how to interpret the representation data enclosed in the payload body.
	- Relevant headers:
		- `Content-Type`
		- `Content-Language`
		- `Content-Location`

### **Content-Type**
- `Content-Type` indicates the `media type` of the associated representation
- **media type**
	- Each type has its own set of possible subtypes, and a MIME type always has both a type and a subtype. An example is: `Content-Type: text/html`
	- `media-type` can also contain parameter (`name=value` pairs), as in `Content-Type: text/html;charset=utf-8`. HTTP uses charset names to indicate or negotiate the character encoding scheme of a textual representation. The type, subtype, and parameter name tokens are case-insensitive. The quoted and unquoted values are equivalent.
	- The following examples are equivalent, but the first one is preferred for consistency
		- `text/html;charset=utf-8`
		- `text/html;charset=UTF-8`
		- `Text/HTML;Charset="utf-8"`
		- `text/html; charset="utf-8"`
- **Browsers use the MIME type, not the file extension, to determine how to process a URL**, so it's important that web servers send the correct MIME type in the response's Content-Type header.
- **A sender that generates a message containing a payload body SHOULD generate a Content-Type header field in that message** unless the intended media type of the enclosed representation is unknown to the sender.
- Important MIME types for web developers
	- `application/octet-stream`: default for binary files
	- `text/plain`: default for textual files
	- `text/css`: CSS files used to style a Web page must be sent with text/css
	- `text/html`: All HTML content should be served with this type
	- `text/Javascript`: JavaScript files should always be served with this type
	- `image/png`, `image/jpeg`...: for Image types, there are different subtypes
	- `multipart/form-data`: can be used when sending the values of a completed HTML Form from browser to server.
	- `application/x-www-form-urlencoded`: the keys and values are encoded in key-value tuples separated by '&', with a '=' between the key and the value.
- [Mozilla doc](https://developer.mozilla.org/en-US/docs/Web/HTTP/Basics_of_HTTP/MIME_types)

### **Content-Language**
- The `Content-Language` header is used to **specify the intended audience of the page**, and can indicate that this is more than one language. `Content-Language: de, en`. If no Content-Language is specified, the default is that the content is intended for all language audiences.
-  **Language tag**: A sequence of one or more case-insensitive subtags, each separated by a hyphen character ("-", %x2D). Whitespace is not allowed within a language tag. Example tags include: `fr`, `en-US`
	- For example, if `"Content-Language: de-DE"` is set, it says that the document is intended for German language speakers (however, it doesn't indicate the document is written in German).
	- Content-Language MAY be applied to any media type -- it is not limited to textual documents.
	- Examples:
		- `Content-Language: de-DE`
		- `Content-Language: en-US`
		- `Content-Language: de-DE, en-CA`
- Difference between `Content-Language`	& `Accept-Language`:
	- `Content-Language` describes the language that a particular piece of content is intended for.
	- `Accept-Language` is the list of languages that a user agent wants content in.
	- `Content-Language` describes content and `Accept-Language` conveys a preference.
- You will typically find a Content-language header in the HTTP metadata when a server holds more than one version of a resource, each in a different language. If the server uses information it has about you to automatically select a particular language version (`content negotiation`), the language version selected will be identified in the HTTP header.
- Since you should always use a language attribute on the html tag (`<html lang="en">`), and the language attribute always overrides the HTTP header information. The HTTP header should be used **only to provide metadata about the intended audience of the document as a whole**, and the language attribute on the html tag should be used to declare the default language of the content.
- [HTTP headers, meta elements and language information](https://www.w3.org/International/questions/qa-http-and-lang)
- [Mozilla doc](https://developer.mozilla.org/en-US/docs/Web/HTTP/Headers/Content-Language)

### **Content-Location**
- The Content-Location header indicates an alternate location for the returned data. The principal use is to indicate the URL of a resource transmitted as the result of content negotiation.
- An example of the use of this header: Let's say that a site's API returns data in JSON, and XML, and the URL is: https://example.com/documents/foo. Depending on the request's Accept header, it can return different URLs for Content-Location: for example https://example.com/documents/foo.json, or https://example.com/documents/foo.xml
- If you create a new blog post through a website's API, then the Content-Location specifies where the post is.
- [Mozilla doc](https://developer.mozilla.org/en-US/docs/Web/HTTP/Headers/Content-Location)

## **Request method**

- It **indicates the purpose** for which the client has made this request
and what is expected by the client as a successful result
- The method token is `case-sensitive`
- All general-purpose servers MUST support the methods `GET` and `HEAD`.
- **GET**: Transfer a current representation of the target
- **HEAD**: Same as GET, but only transfer the status line and header section.
- **POST**: Perform resource-specific processing on the request payload.
- **PUT**: Replace all current representations of the target resource with the request payload.
- **DELETE**: Remove all current representations of the target resource.
- **CONNECT**: Establish a tunnel to the server identified by the target resource.
- **OPTIONS**: Describe the communication options for the target resource.
- **TRACE**: Perform a message loop-back test along the path to the target resource.

### GET

- The GET method requests transfer of a current selected representation for the target resource.
- Only the origin server needs to know how each of its resource identifiers corresponds to an implementation

### HEAD

- The HEAD method is identical to GET except that the server MUST NOT send a message body in the response (i.e., the response terminates at the end of the header section).
- **The server SHOULD send the same header fields in response to a HEAD request** as it would have sent if the request had been a GET, except that the payload header fields MAY be omitted.

### POST

- The POST method requests that the target resource process the representation enclosed in the request according to the resource’s own specific semantics.
- Examples:
	- Providing a block of data, such as the fields entered into an HTML form, to a data-handling process;
	- Posting a message to a bulletin board, newsgroup, mailing list, blog, or similar group of articles;
	- Creating a new resource that has yet to be identified by the origin server;
	- Appending data to a resource’s existing representation(s)

- An origin server indicates response semantics by choosing **an appropriate status code** depending on the result of processing the POST request; almost all of the status codes defined by this specification might be received in a response to POST (the exceptions being 206 (Partial Content), 304 (Not Modified), and 416 (Range Not Satisfiable)).

- If one or more resources has been created on the origin server as a result of successfully processing a POST request, the origin server SHOULD send a 201 (Created) response containing a `Location` header field that provides an identifier for the primary resource created and a representation that describes the status of the request while referring to the new resource(s).

## Content negotiation

- Header fields are sent by a user agent to engage in proactive negotiation of the response content, including `Accept-Charset`, `Accept-Language`
- The preferences sent in these fields apply to any content in the response, including representations of the target resource, representations of error or processing status, and potentially even the miscellaneous text strings that might appear within the protocol.

### Accept-Charset

- The "Accept-Charset" header field can be sent by a user agent to **indicate what charsets are acceptable** in textual response content.
- This field allows user agents capable of understanding more comprehensive or special-purpose charsets to signal that capability to an origin server that is capable of representing information in those charsets.
- The special value "*", if present in the Accept-Charset field, matches every charset that is not mentioned elsewhere in the Accept-Charset field. If no "*" is present in an Accept-Charset field, then any charsets not explicitly mentioned in the field are considered "not acceptable" to the client.
- A request without any Accept-Charset header field implies that the user agent will accept any charset in response.
- If an Accept-Charset header field is present in a request and none of the available representations for the response has a charset that is listed as acceptable, the origin server can either honor the header field, by sending a 406 (Not Acceptable) response, or `disregard the header field by treating the resource as if it is not subject to content negotiation`.

### Accept-Language

- The "Accept-Language" header field can be used by user agents to indicate the set of natural languages that are preferred in the response.
- Each language-range can be given an associated quality value representing an estimate of the user’s preference for the languages specified by that range
- Example: `Accept-Language: da, en-gb;q=0.8, en;q=0.7` -> "I prefer Danish, but will accept British English and other types of English". (no value is the same as q=1)
- A request without any Accept-Language header field implies that the user agent will accept any language in response.
- If the header field is present in a request and none of the available representations for the response have a matching language tag, the origin server can either `disregard the header field by treating the response` as if it is not subject to content negotiation or honor the header field by sending a 406 (Not Acceptable) response. However, the latter is not encouraged, as doing so can prevent users from accessing content that they might be able to use (with translation software, for example).

## Request Context
- The following request header fields provide additional information about the request context, including information about the user, user agent, and resource behind the request: `User-Agent`, `Referer`

### Referer
- The "Referer" header field allows the user agent to specify a URI reference for the resource from which the target URI was obtained.
- A user agent MUST NOT include the `fragment` and `userinfo` components of the URI reference, if any, when generating the Referer field value.
- For example, the client firstly visits `https://studies.cs.helsinki.fi/exampleapp/`, it sends back the `html` file, which contains `<img src='kuva.png' />`. The browser will send a request with `Referer: https://studies.cs.helsinki.fi/exampleapp/` and a request header `GET /exampleapp/kuva.png HTTP/2`
- Another example with HTTP/1.1, when the client firstly visits `https://localhost/` with `GET / HTTP/1.1`, the server returns `text/html` file. The browser will send a request with `Referer: https://localhost/` with `GET /style.css HTTP/1.1`

### User-Agent
- The "User-Agent" header field contains information about the user
agent originating the request
- A user agent SHOULD send a User-Agent field in each request
unless specifically configured not to do so.
- By convention, the product identifiers are listed in decreasing order of their significance for identifying the user agent software.

## Response status codes

- The status-code element is a `three-digit integer code` giving the
result of the attempt to understand and satisfy the request.

- The first digit of the status-code defines the class of response.
	- 1xx (Informational): The request was received, continuing process
	- 2xx (Successful): The request was successfully received, understood, and accepted
		- `200 OK`: success with all request methods
		- `201 Created`: indicates that the request has been fulfilled and has resulted in one or more new resources being created. When a `Location` header is created in the response, or with `POST` request
	- 3xx (Redirection): Further action needs to be taken in order to complete the request
		- `301 Moved Permanently`: The server SHOULD generate a Location header field in the response containing a preferred URI reference for the new permanent URI.
		- `302 Found`: indicates that the target resource resides temporarily under a different URI. The server SHOULD generate a Location header field in the response containing a URI reference for the different URI.
	- 4xx (Client Error): The request contains bad syntax or cannot be fulfilled
		- `400 Bad Request`: indicates that the server cannot or will not process the request due to something that is perceived to be a client error
		- `403 Forbidden`: the server understood the request but refuses to authorize it
		- `404 Not Found`: the origin server did not find a current representation for the target resource or is not willing to disclose that one exists.
		- `405 Method Not Allowed`: the method received in the request-line is known by the origin server but not supported by the target resource.
		- `406 Not Acceptable`: the target resource does not have a current representation that would be acceptable to the user agent (content negotiation headers). The server SHOULD generate a payload containing a list of available representation characteristics and corresponding resource identifiers from which the user or user agent can choose the one most appropriate.
		- `408 Request Timeout`: the server did not receive a complete request message within the time that it was prepared to wait
		- `414 URI Too Long`: the server is refusing to service the request because the request-target is longer than the server is willing to interpret
		- `415 Unsupported Media Type`: the origin server is refusing to service the request because the payload is in a format not supported by this method on the target resource.
	- 5xx (Server Error): The server failed to fulfill an apparently valid request
		- `500 Internal Server Error`: the server encountered an unexpected condition that prevented it from fulfilling the request.
		- `502 Bad Gateway`
		- `504 Gateway Timeout`
		- `505 HTTP Version Not Supported`

> overview of common response code

[![response_code](https://github.com/rbakker96/webserv/wiki/images/response_code.png)](https://github.com/rbakker96/webserv/wiki/CGI)

## Control data (response header fields)

- These response headers supply control data that supplements the status code, directs caching, or instructs the client where to go next, including `Date`, `Location`, `Allow`, `Retry-After`

### Date

- Example: `Date: Tue, 15 Nov 1994 08:12:31 GMT`

### Location

- Used in some responses to refer to a specific resource in relation to the response. The type of relationship is defined by the combination of request method and status code semantics.
- Syntax: `Location = URI-reference`
- For `201 (Created)` responses, the `Location` value refers to the primary resource created by the request.
- For ``3xx (Redirection)` responses, the `Location` value refers to the preferred target resource for automatically redirecting the request.
- The Location response header indicates the URL to redirect a page to. It only provides a meaning when served with a 3xx (redirection) or 201 (created) status response.
- Responses with these status codes should send a Location header: 303, 307, 308, 301, 302.
- In case of resource creation, it indicates the URL to the newly created resource.

> location header in 302 response

[![location_302](https://github.com/rbakker96/webserv/wiki/images/location_302.png)](https://github.com/rbakker96/webserv/wiki/CGI)

### Retry-After

- Servers send the "Retry-After" header field to indicate how long the user agent ought to wait before making a follow-up request. When sent with a 503 (Service Unavailable) response, Retry-After indicates how long the service is expected to be unavailable to the client. When sent with any 3xx (Redirection) response, Retry-After indicates the minimum time that the user agent is asked to wait before issuing the redirected request.

- The value of this field can be either an HTTP-date or a number of seconds to delay after the response is received.

- Syntax: Retry-After = HTTP-date / delay-seconds

- A delay-seconds value is a non-negative decimal integer, representing time in seconds.

- Example 1: Retry-After: Fri, 31 Dec 1999 23:59:59 GMT
- Example 2: Retry-After: 120

## Validator header fields

- Validator header fields convey metadata about the selected representation. In responses to safe requests, validator fields describe the selected representation chosen by the origin server while handling the response. RFC 7232 (Last-Modified header) contains more information.

## Authentication challenges
- Authentication challenges indicate what mechanisms are available for the client to provide authentication credentials in future requests. RFC 7235 (WWW-Authenticate header) contains more information.

## Response context
- These headers contain more information about the target resource for potential use in later requests.

### Allow:

- The "Allow" header field lists the set of methods advertised as supported by the target resource. The purpose of this field is strictly to inform the recipient of valid request methods associated with the resource.

- The actual set of allowed methods is defined by the origin server at the time of each request.  An origin server MUST generate an Allow field in a 405 (Method Not Allowed) response and MAY do so in any other response.  An empty Allow field value indicates that the resource allows no methods, which might occur in a 405 response if the resource has been temporarily disabled by configuration.

### Server:

- The "Server" header field contains information about the software used by the origin server to handle the request, which is often used by clients to help identify the scope of reported interoperability problems, to work around or tailor requests to avoid particular server limitations, and for analytics regarding server or operating system use. An origin server MAY generate a Server field in its responses.

- An origin server SHOULD NOT generate a Server field containing needlessly fine-grained detail and SHOULD limit the addition of subproducts by third parties. Overly long and detailed Server field values increase response latency and potentially reveal internal implementation details that might make it (slightly) easier for attackers to find and exploit known security holes.