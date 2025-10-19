#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/msg.h>
#include <errno.h>

#define MESSAGE_ADDR 0xA
#define MESSAGE_SIZE 100

typedef struct PeticionRegistro {
    int argumento; // Entero de retorno ó, pid del proceso cliente (le corresponde a este enviarlo)
    int numero_registro;
    char descripcion[MESSAGE_SIZE];
} PeticionRegistro;

enum Operaciones {
    leer,
    borrar,
    crear
};

/* 
 * Función que toma un tipo 'PeticionRegistro' y retorna un puntero
 * a un string (o a NULL en caso de error).
 * El retorno será parseado en el siguiente formato:
 *      "<int:arg|ret>,<int:#registro>,<char[MESSAGE_SIZE]:descripcion>"
 * NOTA; Se debe liberar la memoria que se p
*/ 
char* prtostr(const PeticionRegistro pReg);

// Recibe un arreglo de caracteres de cualquier tipo y,
// retorna un tipo 'PeticionRegistro' correspondiente
PeticionRegistro strtoptr(const char *str);

// Crear una cola de mensajes mensajes en MESSAGE_ADDR
int obtenerCola();

#endif