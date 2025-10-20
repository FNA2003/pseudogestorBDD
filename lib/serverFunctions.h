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
/*
 * NOTA: Las siguientes funciones toman el número de registro, no el índice del mismo.
 * Es decir [1; N], a diferencia del índice [0; N).
 *
 * Las siguientes funciones, retornarán siempre 0 en caso de éxito.
 * Pero, en caso de error de parámetros o de ejecución, retornarán un número positivo.
 * Ahora, en caso de error lógico-transaccional retornarán un número negativo.
 * (Llámese error transaccional p.ej.: Borrar un registro vacio, 
 * leer un registro vacio, escribir sobre un registro ocupado, etc)
 */

// Lee el registro #'numeroRegistro' del archivo 'bdd' (abierto en modo lectura binaria)
// Y, lo que se leyó del registro, será copiado en 'lectura'.
long leerRegistro(FILE *bdd, const long numeroRegistro, char lectura[MESSAGE_SIZE]);

// Tratará de borrar el registro #'numeroRegistro' del archivo 'bdd'.
long borrarRegistro(FILE *bdd, const long numeroRegistro);

// Escribe en el #'nRegistro' de la base de datos 'bdd' la cadena de caracteres 'valor'
long escribirRegistro(FILE *bdd, int nRegistro, char valor[MESSAGE_SIZE]);

// Parte de la interfaz que usará el servidor para decidir que hace con cada query
enum TipoPeticion {
    PETICION_INVALIDA = -1,
    
    PETICION_LEER = 10,
    PETICION_BORRAR = 20,
    PETICION_ESCRIBIR = 30,
    PETICION_CREAR = 40,
    PETICION_LOCK = 50,
    PETICION_UNLOCK = 60
};
// Función que, dada una query del cliente, retornará un número que el servidor
// interpretará para saber que tipo de pedido se le dió
enum TipoPeticion interpretarQuery(PeticionRegistro *p);

#endif