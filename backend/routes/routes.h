#ifndef ROUTES_H
#define ROUTES_H

#include <netinet/in.h>
#include <unistd.h>
#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define STATUS_OK "200 OK"
#define STATUS_BAD_500 "500 Internal Error"
#define STATUS_BAD_400 "400 Not Found"
#define CONTENT_TYPE_HTML "text/html"
#define CONTENT_TYPE_CSS "text/css"
#define CONTENT_TYPE_PLAIN "text/plain"

typedef struct {
    char *status;
    char *content_type;
    char *body; 
}Arquivo;


void processa_requisicao(int cliente_fd, char *buffer);

void enviar_resposta(int cliente, Arquivo new_res);

Arquivo ler_arquivo(char *nome_arquivo, const char* content_type);

#endif