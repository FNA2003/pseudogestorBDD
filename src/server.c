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
    printf("La inicialización retornó: %d\n", inicializarBdd(ptrBdd));
    fseek(ptrBdd, 0, SEEK_SET);
    
    char ejemplo[MESSAGE_SIZE] = "Hola, este es un registro de ejemplo\0";
    printf("Escritura del registro retornó: %d\n", escribirRegistro(ptrBdd, 10, ejemplo));
    memset(ejemplo, '\0', MESSAGE_SIZE);
    printf("Lectura del registro retornó: %d\n", leerRegistro(ptrBdd, 10, ejemplo));
    printf("Y, escribió; %s\n", ejemplo);
    printf("Borrar el registro retornó: %d\n", borrarRegistro(ptrBdd, 10));
    printf("Y, si ahora trato de leer el registro, retornará: %d\n", leerRegistro(ptrBdd, 10, ejemplo));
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