#include "common.h"
#include "serverFunctions.h"
#include <signal.h>

sig_atomic_t ejecutar = 1;

void cerrarServicio(int senial);

int main() {
    signal(SIGQUIT, cerrarServicio);
    signal(SIGTERM, cerrarServicio);
    signal(SIGINT, cerrarServicio);

    // TESTING: No será el resultado final
    FILE* ptrBdd = fopen("db.bin", "w+b");

    PeticionRegistro query;
    inicializarBdd(ptrBdd);
    fseek(ptrBdd, 0, SEEK_SET);
    leerRegistro(ptrBdd, 10, query.descripcion);

    printf("%s\n", query.descripcion);
    fclose(ptrBdd);

    return 0;
}


void cerrarServicio(int senial) {
    printf("Cerrando servicio...\n");
    
    ejecutar = 0;

    // Ignoramos las siguientes llamadas, pues, debemos terminar la iteración
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTERM, SIG_IGN);
    signal(SIGINT, SIG_IGN);
}