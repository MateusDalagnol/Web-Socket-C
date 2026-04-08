#include "routes.h"

void enviar_resposta(int cliente, Arquivo new_res) {
    char *res = malloc(strlen(new_res.status) + strlen(new_res.content_type) + strlen(new_res.body) + 58);
    sprintf(res, 
            "HTTP/1.1 %s\r\n"
            "Content-Type: %s\r\n"
            "Content-Length: %ld\r\n"
            "\r\n"
            "%s", 
            new_res.status, new_res.content_type, strlen(new_res.body), new_res.body);
    
    write(cliente, res, strlen(res));
    free(res);
    free(new_res.status);
    free(new_res.body);
    free(new_res.content_type);

}

void processa_requisicao(int cliente_fd, char *buffer) {
    if (strstr(buffer, "GET / ")) {
        Arquivo arquivo_lido = ler_arquivo("./backend/routes/index.html", CONTENT_TYPE_HTML);
        enviar_resposta(cliente_fd, arquivo_lido);
    } 
    else if (strstr(buffer, "GET /style.css ")) {
        Arquivo arquivo_lido = ler_arquivo("./backend/routes/style.css", CONTENT_TYPE_CSS);
        enviar_resposta(cliente_fd, arquivo_lido);
    } 
    else {
    }
}



Arquivo ler_arquivo(char *nome_arquivo, const char* content_type) {
    FILE *arquivo_index = fopen(nome_arquivo, "r");
    Arquivo arquivo_lido;

    if (arquivo_index == NULL)
    {
        strcpy(arquivo_lido.status, STATUS_BAD_500);
        strcpy(arquivo_lido.content_type, CONTENT_TYPE_PLAIN);
        strcpy(arquivo_lido.body, "Erro ao abrir arquivo.");
        return arquivo_lido;
    }

    fseek(arquivo_index, 0, SEEK_END);
    long fsize = ftell(arquivo_index);
    fseek(arquivo_index, 0, SEEK_SET);

    arquivo_lido.body = (char *)malloc((int)fsize + 1);
    arquivo_lido.content_type = (char *)malloc(sizeof(content_type) + 1);
    arquivo_lido.status = (char *)malloc(sizeof(STATUS_OK) + 1);

    fread(arquivo_lido.body, 1, fsize, arquivo_index);
    fclose(arquivo_index);
    arquivo_lido.body[fsize] = 0;

    strcpy(arquivo_lido.status, STATUS_OK);
    strcpy(arquivo_lido.content_type, content_type);

    return arquivo_lido;
}
