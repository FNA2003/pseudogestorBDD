#include "common.h"

// Buscar errores de retorno

/*
 * Función local y PRIVADA para contar la cantidad de elementos
 * que tiene un entero.
 * Ejemplo:
 *      -1 => 2
 *      104 => 3
 *      -360 => 4 
*/
static int contarElemEnteros(int numero) {
    char bufferAux[20];

    if (sprintf(bufferAux, "%d", numero) < 0)
        return 0;

    return strlen(bufferAux);
}

char *prtostr(const PeticionRegistro pReg) {
    char *ret;
    size_t n;

    n = contarElemEnteros(pReg.argumento) + 
        contarElemEnteros(pReg.numero_registro) + 
        strlen(pReg.descripcion) + 
        3; // Comas y caracter nulo
    
    ret = malloc(sizeof(char) * n);

    if (!ret)
        return NULL;

    if (snprintf(ret, n,"%d,%d,%s", pReg.argumento, pReg.numero_registro, pReg.descripcion) < 0) {
        free(ret);
        return NULL;
    }

    return ret;
}
PeticionRegistro strtoptr(const char *str) {
    PeticionRegistro ret;

    // Nota: debemos usar ^\n para asegurar de copiar todo el resto.
    // En caso de que descripcion tenga comas, podría fallar si no lo incluimos
    if (sscanf(str, "%d,%d,%[^\n]", &ret.argumento, &ret.numero_registro, ret.descripcion) != 3) {
    
        // En caso de error, anulamos la estructura
        ret.argumento = -10;
        ret.numero_registro = -10;
        memset(ret.descripcion, '\0', MESSAGE_SIZE);
    }

    return ret;
}

int obtenerColaMensajes() {
    int retVal;


    retVal = msgget((key_t) MESSAGE_ADDR, 0);
    if (errno == ENOENT && retVal < 0) {
        retVal = msgget((key_t) MESSAGE_ADDR, IPC_CREAT | IPC_EXCL | 0600);
    }

    return retVal;
}