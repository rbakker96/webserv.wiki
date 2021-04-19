### RFC 7231: Semantics and content

- **HTTP semantics**
    - Each Hypertext Transfer Protocol (HTTP) message is either a `request` or a `response`.
        - A `server` listens on a connection for a request, parses each message received, interprets the message semantics in relation to the identified request target, and responds to that request with one or more response messages.
        - A `client` constructs request messages to communicate specific intentions, examines received responses to see if the intentions were carried out, and determines how to interpret the results.
    - HTTP semantics include 
        - the intentions defined by each request method (`GET`, `HEAD`, `POST`, `PUT`, `DELETE`, `CONNECT`, `OPTIONS`, `TRACE`)
        - extensions to those semantics that might be described in request header fields (`Accept-Charset`, `Accept-Language`, `Referrer`, `User-Agent`)
        - the meaning of status codes to indicate a machine-readable response (`Informational 1xx`, `Successful 2xx`, `Redirection 3xx`, `Client Error 4xx`, `Server Error 5xx`)
        - and the meaning of other control data and resource metadata that might be given in response header fields (`Location`, `Retry-After`, `Allow`, `Server`)

- **Resources**
    - The target of an HTTP request is called a `resource`.  HTTP does not limit the nature of a resource; it merely defines an interface that might be used to interact with resources. Each resource is identified by a Uniform Resource Identifier (URI)
    - One design goal of HTTP is to **separate resource identification from request semantics**, which is made possible by vesting the request semantics in the request method and a few request-modifying header fields.
    - If there is a conflict between the method semantics and any semantic implied by the URI itself, **the method semantics take precedence**.

- **Pepresentation**
    - For the purposes of HTTP, a "representation" is information that is intended to **reflect a past, current, or desired state of a given resource**, in a format that can be readily communicated via the protocol, and that consists of a set of representation metadata and a potentially unbounded stream of representation data.
    - An origin server might be provided with, or be capable of generating, multiple representations that are each intended to reflect the current state of a target resource.
    - **When a message includes a payload body**, the representation header fields describe how to interpret the representation data enclosed in the payload body.
    - Relevant headers:
		- `Content-Type`
        - `Content-Language`
        - `Content-Location`        

- **HEADER: Content-Type**
    - `Content-Type` indicates the `media type` of the associated representation: either the representation enclosed in the message payload or the selected representation, as determined by the message semantics. The indicated media type defines both the `data format` and how that data is intended to `be processed` by a recipient
	- **media type**
    	- Each type has its own set of possible subtypes, and a MIME type always has both a type and a subtype. An example is: `Content-Type: text/html`
		- `media-type` can also contain parameter (`name=value` pairs), as in `Content-Type: text/html;charset=utf-8`. HTTP uses charset names to indicate or negotiate the character encoding scheme of a textual representation. The type, subtype, and parameter name tokens are case-insensitive. The quoted and unquoted values are equivalent.
		- The following examples are equivalent, but the first one is preferred for consistency
            - text/html;charset=utf-8
            - text/html;charset=UTF-8
            - Text/HTML;Charset="utf-8"
            - text/html; charset="utf-8"
    - **A sender that generates a message containing a payload body SHOULD generate a Content-Type header field in that message** unless the intended media type of the enclosed representation is unknown to the sender. If a Content-Type header field is not present, the recipient MAY either assume a media type of `"application/octet-stream"` or examine the data to determine its type.
    - **Browsers use the MIME type, not the file extension, to determine how to process a URL, so it's important that web servers send the correct MIME type in the response's Content-Type header.**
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

- **HEADER: Content-Language**
	
	- The `"Content-Language"` header field describes the natural language(s) of the intended audience for the representation. The Content-Language header is used to **specify the intended audience of the page**, and can indicate that this is more than one language. `Content-Language: de, en`. If no Content-Language is specified, the default is that the content is intended for all language audiences.
	- **Language tag**: A sequence of one or more case-insensitive subtags, each separated by a hyphen character ("-", %x2D). Whitespace is not allowed within a language tag.  Example tags include: `fr`, `en-US`	
	- For example, if `"Content-Language: de-DE"` is set, it says that the document is intended for German language speakers (however, it doesn't indicate the document is written in German).
	- Content-Language MAY be applied to any media type -- it is not limited to textual documents.
	- Examples:
		- `Content-Language: de-DE`
		- `Content-Language: en-US`
		- `Content-Language: de-DE, en-CA`
	- Difference between `Content-Language`	& `Accept-Language`:
		- `Content-Language` describes the language that a particular piece of content is intended for. 
		- `Accept-Language` is the list of languages that a user agent wants content in. 
		- Content-Language describes content and Accept-Language conveys a preference.
	- For example, you will typically find a Content-language header in the HTTP metadata when a server holds more than one version of a resource, each in a different language. If the server uses information it has about you to automatically select a particular language version ('content negotiation'), the language version selected will be identified in the HTTP header.
	- Since you should always use a language attribute on the html tag (`<html lang="en">`), and the language attribute always overrides the HTTP header information. The HTTP header should be used **only to provide metadata about the intended audience of the document as a whole**, and the language attribute on the html tag should be used to declare the default language of the content.
	- [HTTP headers, meta elements and language information](https://www.w3.org/International/questions/qa-http-and-lang)
	- [Mozilla doc](https://developer.mozilla.org/en-US/docs/Web/HTTP/Headers/Content-Language)

- **HEADER: Content-Location**
	- The Content-Location header indicates an alternate location for the returned data. The principal use is to indicate the URL of a resource transmitted as the result of content negotiation.
	- [Mozilla doc](https://developer.mozilla.org/en-US/docs/Web/HTTP/Headers/Content-Location)