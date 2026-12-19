#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <makr0hard/stringmanip.h>

enum methods {
    UNKNOWN,
    OPTIONS,
    GET,
    POST,
    PUT,
    PATCH,
    DELETE
};

char* word_at_nbr (char* string, int nbr) {
    char* word = "";
    if (nbr != 0) {
        word = strtok(string, " ");
    }
    for (int i = 1; i < nbr; i++) {
        word = strtok(NULL, " ");
    }
    puts(word);
    puts(word);
    return word;
}

typedef enum methods methods_t;

typedef struct {
    methods_t method;
    char* path;
    //int httpversion;
} RequestInfo;

methods_t method_from_str (char* request) {//TODO : Find out why that's not working
    strncpy(line, request, LINE_SIZE - 1);
    char* method_name_str = split_space(0); //word_at_nbr(request, 1);//SEGFAULT ?
    if (method_name_str == NULL) {
        puts("segfault ?");
        return UNKNOWN;
    }
    if (strcmp(method_name_str, "GET") == 0) {
        return GET;
    } else if (strcmp(method_name_str, "POST") == 0) {
        return POST;
    } else {
        return UNKNOWN;
    }
}

char* path_from_str (char* request) {
    strncpy(line, request, LINE_SIZE - 1);
    char* path = split_space(1);
    return path;
}

RequestInfo examinate_request(char* request) {
    RequestInfo requestInfo;
    requestInfo.method = method_from_str(request);
    requestInfo.path = path_from_str(request);
    puts(requestInfo.path);
    return requestInfo;
}

int send_better_response (int client, int code, char* content_type, char* body, char* err_name) {
    char head[1024];
    if (err_name == NULL) {
        snprintf(head, sizeof(head), "HTTP/1.1 %d OK \r\n", code);
    }
    snprintf(head, sizeof(head), "HTTP/1.1 %d %s \r\n", code, err_name);

    char content_type_send[1024];
    snprintf(content_type_send, sizeof(content_type_send), "Content-Type: %s\r\n", content_type);

    long length = strlen(body);
    char content_length [48];
    snprintf(content_length, sizeof(content_length), "Content-Length: %d\r\n", length);

    long sizeof_crap = sizeof(head) + sizeof(content_type_send) + sizeof(content_length) + strlen("Connexion: close\r\n\r\n") + strlen(body);
    char* response = (char *)malloc(sizeof_crap);
    if (response == NULL) {
        free(response);
        return 1;
    }
    snprintf(response, sizeof_crap, "%s%s%s%s%s", head, content_type_send, content_length, "Connexion: close\r\n\r\n", body);

    send(client, response, strlen(response), 0);
    free(response);
    return 0;
}
