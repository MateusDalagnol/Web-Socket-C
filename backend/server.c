#include "server.h"
#include "routes/routes.h"

Servidor cria_servidor(int porta)
{

    Servidor s;
    s.porta = porta;
    int opt = 1;

    s.socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(s.socket_fd <0){
        perror("Falha ao criar socket");
        exit(EXIT_FAILURE);
    }

    setsockopt(s.socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    s.endereco.sin_family = AF_INET;
    s.endereco.sin_addr.s_addr = INADDR_ANY;
    s.endereco.sin_port = htons(8000);

    while (bind(s.socket_fd, (struct sockaddr *)&s.endereco, sizeof(s.endereco)) < 0)
    {
        printf("\33[1F");
        printf("Porta 8000 ocupada... tentando novamente em 1s\n");

        sleep(1);
    } 

    return s;

}

void iniciar_escuta(Servidor *s){

    listen(s->socket_fd, 10);
    printf("Servidor ouvindo na porta %d\n", s->porta);

    while (1){
        struct sockaddr_in endereco_cliente;

        socklen_t tamanho_addr = sizeof(endereco_cliente);

        int new_socket = accept(s->socket_fd, (struct sockaddr *)&endereco_cliente, &tamanho_addr);

        if(new_socket < 0){
            perror("Falha ao aceitar conexao");
            continue;
        }

        char buffer[2048] = {0};
        read(new_socket, buffer, 2048);
        printf("%s", buffer);

        processa_requisicao(new_socket, buffer);

        close(new_socket);
    }   

}