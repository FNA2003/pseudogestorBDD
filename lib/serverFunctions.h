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

/*
 Funciones para:
    - Agregar registros (En EOF)
    - Modificar registros
    - Borrar registros
    - Leer registro
*/

// Lectura del registro, el valor se colocará en el parámetro 'lectura'
// En caso de éxito, retorna 0, en caso de error otro número
// La lectura es desde 1 hasta N (con N; cantidad de registros)
int leerRegistro(FILE *bdd, const unsigned int numeroRegistro, char lectura[MESSAGE_SIZE]);

#endif