#include "common.h"
#include <signal.h>

sig_atomic_t ejecutar = 1;

void cerrarServicio(int senial);

int main() {
    signal(cerrarServicio, SIGQUIT);
    signal(cerrarServicio, SIGTERM);
    signal(cerrarServicio, SIGINT);

    return 0;
}


void cerrarServicio(int senial) {
    printf("Cerrando servicio...\n");
    
    ejecutar = 0;

    // Ignoramos las siguientes llamadas, pues, debemos terminar la iteración
    signal(SIG_IGN, SIGQUIT);
    signal(SIG_IGN, SIGTERM);
    signal(SIG_IGN, SIGINT);
}