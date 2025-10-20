#ifndef LOCKS_H
#define LOCKS_H

#include <unistd.h>

// Lista simplemente enlazada
typedef struct Lock {
    pid_t holder;
    long numero_registro;
    Lock *siguiente;
}Lock;


// Retorna el pid del proceso que lockeo el registro
// O, -1 en caso de que no haya un lock para este registro
// Se puede buscar por proceso "holder" o por regristro bloqueado
pid_t registroAsignado(Lock *inicioLista, pid_t *h, long *nReg);

// Elimina la referencia al lockeo EXISTENTE
// Se puede buscar por proceso "holder" o por regristro bloqueado
int borrarLock(Lock *inicioLista, pid_t *h, long *nReg);

// Agrega una cadena a la lista en el final
int crearLock(Lock *inicioLista, pid_t h, long nReg);

// Borrar todas las asignaciones dinámicas de la lista enlazada
int limpiarCadena(Lock *inicioLista);

#endif