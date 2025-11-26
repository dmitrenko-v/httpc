#include "consts.h"
#include "http.h"
#include "responses.h"
#include <string.h>

const char *generate_response(const char *request) {
    const char *first_line = strtok(request, CRLF);

    const char *http_method = strtok(first_line, " ");

    if (strcmp(http_method, HTTP_GET_METHOD) != 0) {
        return METHOD_NOT_ALLOWED_RESPONSE;
    }

    const char *path = strtok(NULL, " ");

    if (strcmp(path, ROOT_URL) == 0) {
        return MOVED_PERMANENTLY_RESPONSE;
    }

    if (strcmp(path, HTML_URL) != 0) {
        return NOT_FOUND_RESPONSE;
    }

    const char *protocol = strtok(NULL, " ");

    if (strcmp(protocol, PROTOCOL) != 0) {
        return BAD_REQUEST_RESPONSE;
    }

    return OK_RESPONSE
}
