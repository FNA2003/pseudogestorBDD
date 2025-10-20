#include "clientFunctions.h"


int crearPeticionLectura(PeticionRegistro *p, int numero) {
    if (p == NULL || numero <= 0) return 1;

    p->argumento = getpid();
    strcpy(p->descripcion, "leer");
    p->numero_registro = numero;

    return 0;
}

int crearPeticionBorrado(PeticionRegistro *p, int numero) {
    if (p == NULL || numero <= 0) return 1;

    p->argumento = getpid();
    strcpy(p->descripcion, "borrar");
    p->numero_registro = numero;

    return 0;
}

int crearPeticionEscritura(PeticionRegistro *p, int numero, const char contenido[MESSAGE_SIZE]) {
    if (p == NULL || numero <= 0 || contenido == NULL) return 1;

    p->argumento = getpid();
    strcpy(p->descripcion, contenido);
    p->numero_registro = numero;

    return 0;
}

int crearPeticionCreacion(PeticionRegistro *p, const char contenido[MESSAGE_SIZE]) {
    if (p == NULL || contenido == NULL) return 1;

    p->argumento = getpid();
    strcpy(p->descripcion, contenido);
    p->numero_registro = -1;

    return 0;
}