Conditional requests are HTTP requests that include one or more header fields indicating a precondition to be tested before applying method semantics to the target resource.

Some use cases are: caching, and partially downloading files.

More information is found here: https://developer.mozilla.org/en-US/docs/Web/HTTP/Conditional_requests

(I'm not sure if we actually need to handle the use cases)

- Last-Modified (Response header)

The "Last-Modified" header field in a response provides a timestamp indicating the date and time at which the origin server believes the selected representation was last modified, as determined at the conclusion of handling the request.

Last-Modified = HTTP-date

Example:

Last-Modified: Tue, 15 Nov 1994 12:45:26 GMT

The preferred behaviour for an origin server is to send both a Last-Modified value in successful responses to a retrieval request.