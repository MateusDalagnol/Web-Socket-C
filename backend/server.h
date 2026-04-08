#ifndef SERVER_H
#define SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/socket.h>
#include "routes/routes.h"
#include <netinet/in.h>

typedef struct {
    int socket_fd;
    struct sockaddr_in endereco;
    int porta;
       
}Servidor;

Servidor cria_servidor(int porta);


void iniciar_escuta(Servidor *s);

#endif


