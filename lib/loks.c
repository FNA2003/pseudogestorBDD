#include "loks.h"

pid_t registroAsignado(Lock *inicioLista, long nReg) {
    if (!inicioLista) return -1;

    for (Lock *ptr = inicioLista; ptr; ptr = ptr->siguiente) {
        if (ptr->numero_registro == nReg)
            return ptr->holder;
    }

    return -2;
}

int borrarLock(Lock **inicioLista, pid_t *h, long *nReg) {
    if (!h || !nReg) return -1; // Se debe buscar por registro o holder, pero debe haber uno

    Lock *actual = *inicioLista;
    Lock *prev = NULL;

    while (actual) {
        // Si encontramos en una posición el lock
        if ((h && actual->holder == *h) || (nReg && actual->numero_registro == *nReg)) {
            // Verificamos si estamos borrando un registro de 'cuerpo'
            if (prev) {
                prev->siguiente = actual->siguiente;
            } else {
                // O, si estamos borrando el primer nodo
                *inicioLista = actual->siguiente;
            }
            free(actual);
            return 0;
        }
        prev = actual;
        actual = actual->siguiente;
    }

    return -1;
}


int crearLock(Lock **inicioLista, pid_t h, long nReg) {
    if (!inicioLista) return -1; // Verificamos que halla un puntero

    Lock *nuevo = malloc(sizeof(Lock));
    if (!nuevo) return -1;

    nuevo->holder = h;
    nuevo->numero_registro = nReg;
    nuevo->siguiente = NULL;

    // Si el puntero es a nulo, creamos el primer elemento
    if (!*inicioLista) {
        *inicioLista = nuevo;
    } else {
        // Si ya hay elementos, buscamos el último Lock y le agregamos como siguiente este nuevo
        Lock *ultimo = *inicioLista;
        while (ultimo->siguiente) ultimo = ultimo->siguiente;
        ultimo->siguiente = nuevo;
    }

    return 0;
}

int limpiarCadena(Lock *inicioLista) {
    if (!inicioLista) return -1;

    // Borro de adelante para atras
    Lock *ptrAnt = inicioLista;
    for (Lock *ptrSig = inicioLista; ptrSig; ) {
        free(ptrAnt);
        ptrAnt = ptrSig;
        ptrSig = ptrSig->siguiente;
    }
}