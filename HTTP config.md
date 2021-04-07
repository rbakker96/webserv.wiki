### source
 - [understanding nginx config file](https://www.digitalocean.com/community/tutorials/understanding-the-nginx-configuration-file-structure-and-configuration-contexts)

### intro
- In computing, configuration files (commonly known simply as config files) are files used to configure the parameters and initial settings for some computer programs. They are used for user applications, server processes and operating system settings.

- Most computer programs only read their configuration files at startup. (this will also be the case for our webserv).

### The Server Context
- The “server” context is declared within the “http” context. This is our first example of nested, bracketed contexts. It is also the first context that allows for multiple declarations.

- The general format for server context may look something like this. Remember that these reside within the http context:


    server {

        # first server context

    }

    server {

        # second server context

    }

- The reason for allowing multiple declarations of the server context is that `each instance defines a specific virtual server to handle client requests`. You can have as many server blocks as you need, each of which can handle a specific subset of connections.

- Due to the possibility and likelihood of multiple server blocks, this context type is also the first that Nginx must use a selection algorithm to make decisions. Each client request will be handled according to the configuration defined in a single server context, so Nginx must decide which server context is most appropriate based on details of the request.

- The directives which decide if a server block will be used to answer a request are:
	- `listen`: The ip address / port combination that this server block is designed to respond to. If a request is made by a client that matches these values, this block will potentially be selected to handle the connection.
	- `server_name`: This directive is the other component used to select a server block for processing. If there are multiple server blocks with listen directives of the same specificity that can handle the request, Nginx will parse the “Host” header of the request and match it against this directive.

### The Location Context

- The next context that you will deal with regularly is the location context. Location contexts share many relational qualities with server contexts. For example, multiple location contexts can be defined, each location is used to handle a certain type of client request, and each location is selected by virtue of matching the location definition against the client request through a selection algorithm.

- While the directives that determine whether to select a server block are defined within the server context, the component that decides on a location’s ability to handle a request is located in the location definition (the line that opens the location block).

- The general syntax looks like this:

    location match_modifier location_match {
        . . .
    }

- While server contexts are selected based on the requested IP address/port combination and the host name in the “Host” header, `location blocks further divide up the request handling within a server block by looking at the request URI`. The request URI is the portion of the request that comes after the domain name or IP address/port combination.

- So, if a client requests http://www.example.com/blog on port 80, the http, www.example.com, and port 80 would all be used to determine which server block to select. After a server is selected, the /blog portion (the request URI), would be evaluated against the defined locations to determine which further context should be used to respond to the request.

- Many of the directives you are likely to see in a location context are also available at the parent levels. New directives at this level allow you to reach locations outside of the document root (alias), mark the location as only internally accessible (internal), and proxy to other servers or locations (using http, fastcgi, scgi, and uwsgi proxying).

- It should be noted that using an index file causes an internal redirect, and the request can be processed in a different location. For example, with the following configuration:

    location = / {
        index index.html;
    }

- a “/” request will actually be processed in the second location as “/index.html”.
