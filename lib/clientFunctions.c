#include "clientFunctions.h"


int crearPeticionLectura(PeticionRegistro *p) {
    if (p == NULL) return 1;
    char aux[MESSAGE_SIZE]; // Buffer auxiliar para tomar numero_registro

    p->argumento = getpid();
    strcpy(p->descripcion, "leer");

    // Obtenemos el número de registro
    printf("|- Introduzca el número de registro a leer: ");
    if (fgets(aux, MESSAGE_SIZE, stdin) == NULL) return 2;
    printf("\n");

    // Lo validamos y su conversión a entero
    if((p->numero_registro = atoi(aux)) < 1) return 3;

    return 0;
}

int crearPeticionBorrado(PeticionRegistro *p) {
    if (p == NULL) return 1;
    char aux[MESSAGE_SIZE]; // Buffer auxiliar para tomar numero_registro

    p->argumento = getpid();
    strcpy(p->descripcion, "borrar");

    // Obtenemos el número de registro
    printf("|- Introduzca el número de registro a borrar: ");
    if (fgets(aux, MESSAGE_SIZE, stdin) == NULL) return 2;
    printf("\n");

    // Lo validamos y su conversión a entero
    if((p->numero_registro = atoi(aux)) < 1) return 3;

    return 0;
}

int crearPeticionEscritura(PeticionRegistro *p) {
    if (p == NULL) return 1;
    char aux[MESSAGE_SIZE]; // Buffer auxiliar para tomar numero_registro

    p->argumento = getpid();

    // Obtenemos el número de registro
    printf("|- Introduzca el número de registro a escribir: ");
    if (fgets(aux, MESSAGE_SIZE, stdin) == NULL) return 2;
    printf("\n");

    // Lo validamos y su conversión a entero
    if((p->numero_registro = atoi(aux)) < 1) return 3;

    // Obtenemos la descripción a escribir
    printf("|- Valor que desea escribir: ");
    if (fgets(p->descripcion, MESSAGE_SIZE, stdin) == NULL) return 4;
    printf("\n");
    
    p->descripcion[strlen(p->descripcion) - 1] = '\0'; // Por las dudas

    return 0;
}

int crearPeticionCreacion(PeticionRegistro *p) {
    if (p == NULL) return 1;

    p->argumento = getpid();
    p->numero_registro = -1;

    // Obtenemos la descripción a escribir
    printf("|- Valor que desea dar de alta: ");
    if (fgets(p->descripcion, MESSAGE_SIZE, stdin) == NULL) return 4;
    printf("\n");
    
    p->descripcion[strlen(p->descripcion) - 1] = '\0'; // Por las dudas

    return 0;
}

int crearPeticionLockeo(PeticionRegistro *p) {
    if (!p) return 1;
    char aux[MESSAGE_SIZE]; // Buffer auxiliar para tomar numero_registro

    p->argumento = getpid();

    // Obtenemos el número de registro
    printf("|- Introduzca el número de registro a bloquear: ");
    if (fgets(aux, MESSAGE_SIZE, stdin) == NULL) return 2;
    printf("\n");

    // Lo validamos y su conversión a entero
    if((p->numero_registro = atoi(aux)) < 1) return 3;
 
    // Mensaje indicativo de la petición de lockeo
    strcpy(p->descripcion, "lock");

    return 0;
}

int crearPeticionDesbloqueo(PeticionRegistro *p) {
    if (!p) return 1;
    char aux[MESSAGE_SIZE]; // Buffer auxiliar para tomar numero_registro

    p->argumento = getpid();

    // Obtenemos el número de registro
    printf("|- Introduzca el número de registro a desbloquear: ");
    if (fgets(aux, MESSAGE_SIZE, stdin) == NULL) return 2;
    printf("\n");

    // Lo validamos y su conversión a entero
    if((p->numero_registro = atoi(aux)) < 1) return 3;
 
    // Mensaje indicativo de la petición de lockeo
    strcpy(p->descripcion, "unlock");

    return 0;
}