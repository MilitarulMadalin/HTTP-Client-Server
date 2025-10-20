#include <stdlib.h>     /* exit, atoi, malloc, free */
#include <stdio.h>
#include <unistd.h>     /* read, write, close */
#include <string.h>     /* memcpy, memset */
#include <sys/socket.h> /* socket, connect */
#include <netinet/in.h> /* struct sockaddr_in, struct sockaddr */
#include <netdb.h>      /* struct hostent, gethostbyname */
#include <arpa/inet.h>

#include "helper.h"

char *compute_get_request(const char *host, const char *url, const char *cookie,
                          const char *token) {
	char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(BUFLEN, sizeof(char));

    sprintf(line, "GET %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    if (cookie != NULL && strlen(cookie) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Cookie: %s", cookie);
        compute_message(message, line);
    }

    if (token != NULL && strlen(token) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    compute_message(message, "");
    free(line);

    return message;
}

char *compute_post_request(const char *host, const char *url,
                           const char *content_type,
                           const char *body_data,
                           const char *cookie,
                           const char *token) {
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(BUFLEN, sizeof(char));

    char *body_data_buffer = (char *)calloc(BUFLEN, sizeof(char));
    memset(body_data_buffer, 0, BUFLEN);
    strcat(body_data_buffer, body_data);

    sprintf(line, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);

    sprintf(line, "Content-Length: %zu", strlen(body_data_buffer));
    compute_message(message, line);

    if (cookie != NULL && strlen(cookie) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Cookie: %s", cookie);
        compute_message(message, line);
    }

    if (token != NULL && strlen(token) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    compute_message(message, "");

    memset(line, 0, LINELEN);
    strcat(message, body_data_buffer);

    free(body_data_buffer);
    free(line);

    return message;
}

char *compute_delete_request(const char *host, const char *url,
                            const char *cookie, const char *token) {
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(BUFLEN, sizeof(char));

    sprintf(line, "DELETE %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    if (cookie != NULL && strlen(cookie) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Cookie: %s", cookie);
        compute_message(message, line);
    }

    if (token != NULL && strlen(token) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    compute_message(message, "");
    free(line);

    return message;
}

char *compute_put_request(const char *host, const char *url,
                         const char *content_type,
                         const char *body_data,
                         const char *cookie,
                         const char *token) {
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(BUFLEN, sizeof(char));

    char *body_data_buffer = (char *)calloc(BUFLEN, sizeof(char));
    memset(body_data_buffer, 0, BUFLEN);
    strcat(body_data_buffer, body_data);

    sprintf(line, "PUT %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);

    sprintf(line, "Content-Length: %zu", strlen(body_data_buffer));
    compute_message(message, line);

    if (cookie != NULL && strlen(cookie) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Cookie: %s", cookie);
        compute_message(message, line);
    }

    if (token != NULL && strlen(token) > 0) {
        memset(line, 0, LINELEN);
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    compute_message(message, "");

    memset(line, 0, LINELEN);
    strcat(message, body_data_buffer);

    free(body_data_buffer);
    free(line);

    return message;
}
 
