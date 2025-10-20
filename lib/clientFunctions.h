#ifndef CLIENT_FUNCTIONS_H
#define CLIENT_FUNCTIONS_H

#include "common.h"

/*
 * Las siguientes funciones escriben sobre
 * la dirección de la PeticionRegistro que se pase
 * los datos necesarios por el protocolo establecido.
 * NOTA; El cliente espere a la respuesta del message queue
 * con tipo = su pid.
 * 
 * Por otro lado, todas estas retornan 0 en caso de éxito,
 * un número positivo en caso contrario.
 */

int crearPeticionLectura(PeticionRegistro *p, int numero);

int crearPeticionBorrado(PeticionRegistro *p, int numero);

int crearPeticionEscritura(PeticionRegistro *p, int numero, const char contenido[MESSAGE_SIZE]);

int crearPeticionCreacion(PeticionRegistro *p, const char contenido[MESSAGE_SIZE]);


#endif