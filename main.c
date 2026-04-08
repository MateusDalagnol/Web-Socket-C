#include "backend/server.h"

#define PORT 8000

int main(){

    Servidor server = cria_servidor(PORT);

    iniciar_escuta(&server);

    return 0;
}