#ifndef SERVER_FUNCTIONS_H
#define SERVER_FUNCTIONS_H

#include "common.h"

#define REGISTROS_INICIALES 1000

enum Estados {
    LIBRE = 0,
    OCUPADO = 1,
    BORRADO = 2
};

typedef struct Registro {
    enum Estados estado;
    char descripcion[MESSAGE_SIZE];
} Registro;


// Dado un archivo, creo #REGISTROS_INICIALES libres desde SEEK_SET
// En caso de éxito, retorna 0, en caso de error un número distinto a este
int inicializarBdd(FILE *bdd);

// Función para dar de alta un registro en EOF con contenido = entrada
// Este retornará el numero de registro en caso de éxito
// O, un número negativo en caso contrario
long crearRegistro(FILE *bdd, char entrada[MESSAGE_SIZE]);

// Lectura del registro, el valor se colocará en el parámetro 'lectura'
// En caso de éxito, retorna 0, en caso de error retorna otro número postivo
// Pero, si el error es lógico-transaccional; retorna un número negativo
// La lectura es desde 1 hasta N (con N; cantidad de registros)
int leerRegistro(FILE *bdd, const long numeroRegistro, char lectura[MESSAGE_SIZE]);
#endif