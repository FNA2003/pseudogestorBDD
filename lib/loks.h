#ifndef LOCKS_H
#define LOCKS_H

#include <stdlib.h>
#include <sys/types.h>

// Lista simplemente enlazada
typedef struct Lock {
    pid_t holder;
    long numero_registro;
    struct Lock *siguiente;
}Lock;


// Dado un puntero al inicio de una lista simplemente enlazada Lock
// Busca si existe el registro nReg en esta, si lo encuentra,
// Retorna el pid_t que se le asignó, sino, un número negativo
pid_t registroAsignado(Lock *inicioLista, long nReg);

// Se pide un puntero al puntero de inicio de la lista simplemente enlzada (Lock *p; borrarLock(&p,...))
// Esto es para borrar uno (mas) lockeo dado por un pid_t
// o hacia un registro sin importar quien lo hizo.
// Retorna 0 en caso de éxito, < 0 en caso contrario. 
int borrarLock(Lock **inicioLista, pid_t *h, long *nReg);

// Se pide un puntero al puntero de inicio de lock
// Esto es por si es el primer elemento (no hay)
// Si pudo agregar el lock a la lista, retorna 0, <0 caso contrario
int crearLock(Lock **inicioLista, pid_t h, long nReg);

// Borra todos los loks asignados, incluido aquel al que apunte el inicio de lista
int limpiarCadena(Lock **inicioLista);

#endif
