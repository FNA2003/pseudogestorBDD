#include "loks.h"

// Funcion local que retorna un puntero al último elemento de la lista enlazada
static Lock *utlimoLock(Lock *inicioLista) {
    if (!inicioLista) return inicioLista;

    Lock *pAnterior = inicioLista;
    Lock *pSiguiente = inicioLista->siguiente;

    while(pSiguiente) {
        pAnterior = pSiguiente;
        pSiguiente = pSiguiente->siguiente;
    }

    return pAnterior;
}

pid_t registroAsignado(Lock *inicioLista, long nReg) {
    if (!inicioLista) return -1;

    for (Lock *ptr = inicioLista; ptr; ptr = ptr->siguiente) {
        if (ptr->numero_registro == nReg)
            return ptr->holder;
    }

    return -2;
}

int borrarLock(Lock *inicioLista, pid_t *h, long *nReg) {
    if (inicioLista == NULL) return -1;
    if (!h && !nReg) return -2; // Se puede buscar por un parámetro u otro, pero deben existir

    Lock *ptrPrev = inicioLista;
    
    for (Lock *ptrSig = inicioLista; ptrSig; ptrSig = ptrSig->siguiente) {
        // Si hallamos el lock:
        if ((nReg && ptrSig->numero_registro == *nReg) || (h && ptrSig->holder == *h)) {
            // Borramos la referencia anterior por la del siguiente
            ptrPrev->siguiente = ptrSig->siguiente;
            free(ptrSig);
            return 0;
        }
        ptrPrev = ptrSig;
    }

    return -3; // No se encontró che
}

int crearLock(Lock *inicioLista, pid_t h, long nReg) {
    if (inicioLista == NULL) return -1;
    if (h <= 0 || nReg <= 0) return -2;

    Lock *ptrFin = utlimoLock(inicioLista);
    
    Lock *nuevoLock = malloc(sizeof(Lock));

    if (!nuevoLock) return -3;

    nuevoLock->siguiente = NULL;
    nuevoLock->numero_registro = nReg;
    nuevoLock->holder = h;

    ptrFin->siguiente = nuevoLock;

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
    
    free(ptrAnt); // Último nodo
}