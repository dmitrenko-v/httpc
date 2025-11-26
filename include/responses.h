#ifndef RESPONSES_H
#define RESPONSES_H

#include "consts.h"

#define METHOD_NOT_ALLOWED_RESPONSE (PROTOCOL " " "405 Method Not Allowed" CRLF "Content-Length: 0" CRLF CRLF)
#define NOT_FOUND_RESPONSE (PROTOCOL " " "404 Not Found" CRLF "Content-Length: 0" CRLF CRLF)
#define BAD_REQUEST_RESPONSE (PROTOCOL " " "400 Bad Request" CRLF "Content-Length: 0" CRLF CRLF)
#define MOVED_PERMANENTLY_RESPONSE (PROTOCOL " " "301 Moved Permanently" CRLF "Location: " SERVER_URL ":8080" HTML_URL CRLF "Content-Length: 0" CRLF CRLF)
#define OK_RESPONSE_HEADERS PROTOCOL " " "200 OK" CRLF "Content-Type: text/html" CRLF
#define OK_RESPONSE OK_RESPONSE_HEADERS "Content-Length: 21" CRLF CRLF "<h1>Hello World!</h1>";

#endif
