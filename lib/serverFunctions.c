#include "serverFunctions.h"

int inicializarBdd(FILE *bdd) {
    if (bdd == NULL) return 1;

    // Defino un registro vacio sin información que usaré en cada registro a crear
    Registro registroVacio;

    registroVacio.estado = LIBRE;
    memset(&registroVacio.descripcion, 0, MESSAGE_SIZE);
    
    
    if (fseek(bdd, 0, SEEK_SET) != 0) return 2;

    /* Después de varias pruebas, la mejor forma de almacenar varios registros, es de a uno
    desconozco por que pero, corrompe registroVacio si hago muchos de golpe*/
    for (int i = 0; i < REGISTROS_INICIALES; i++)
        if (fwrite(&registroVacio, sizeof(Registro), 1, bdd) != 1) return 3;

    return 0;
}

int leerRegistro(FILE *bdd, const unsigned int numeroRegistro, char lectura[MESSAGE_SIZE]) {
    if (bdd == NULL || lectura == NULL || numeroRegistro <= 0) return 1;

    unsigned long numeroRegistros;
    Registro valor;

    // Validamos si se quiere leer un registro inexistente
    fseek(bdd, 0, SEEK_END);
    numeroRegistros = (unsigned long) ftell(bdd) / sizeof(Registro);
    if (numeroRegistro > numeroRegistros) return 2;

    // Nos movemos desde el inicio al registro que se quiere leer
    fseek(bdd, sizeof(Registro) * (numeroRegistro - 1), SEEK_SET);
    
    if (fread(&valor, sizeof(Registro), 1, bdd) != 1) return 3;

    strcpy(lectura, valor.descripcion);

    return 0;
}