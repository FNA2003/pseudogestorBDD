#include "common.h"
#include "clientFunctions.h"


int main(void) {
    int msgid; // Id de cola de mensajes
    msgbuf mensaje; // Estructura a enviar en el message queue
    // De acá obtenemos la opción que se selecciona de la lista
    char opcion[MESSAGE_SIZE];
    int opcionEnt;


    msgid = obtenerColaMensajes();
    if (msgid <= 0) {
        perror("No se pudo obtener la cola de mensajes");
        exit(EXIT_FAILURE);
    }

    do {
        printf("Ingrese una de las siguentes opciones:\t(PID:%d)\n\
            \t1. Leer un Registro\n\
            \t2. Borrar un Registro\n\
            \t3. Escribir en un Registro existente\n\
            \t4. Dar de alta un Registro\n\
            \t5. Lockear un Registro\n\
            \t6. Desbloquear Registro\n\n\
            \t10. Salir\n", getpid());

        // Casteo de las opciones
        fgets(opcion, MESSAGE_SIZE, stdin);
        opcionEnt = atoi(opcion);
        if (opcionEnt <= 0 || opcionEnt > 10) continue;

        // Tipo definido en common.h que especifica el mensaje type que recibe el server 
        mensaje.mtype = SERV_TYPE;

        switch (opcionEnt)
        {
        case 1:  crearPeticionLectura(&mensaje.mdata);    break;
        case 2:  crearPeticionBorrado(&mensaje.mdata);    break;
        case 3:  crearPeticionEscritura(&mensaje.mdata);  break;
        case 4:  crearPeticionCreacion(&mensaje.mdata);   break;
        case 5:  crearPeticionLockeo(&mensaje.mdata);     break;
        case 6:  crearPeticionDesbloqueo(&mensaje.mdata); break;
        case 10: break;
        default:
            printf("Opción inválida\n");
            continue; // Vuelve al inicio del while
        }

        // Pequeña validación :p
        if (opcionEnt == 10) break;

        // Envío un mensaje o muestro el error en caso de este
        if (msgsnd(msgid, &mensaje, sizeof(PeticionRegistro), 0) < 0) {
            perror("Error al enviar el mensaje!");
            exit(EXIT_FAILURE);
        }

        // Cambio el tipo de recepción por el pid propio
        mensaje.mtype = getpid();
        if (msgrcv(msgid, &mensaje, sizeof(PeticionRegistro), mensaje.mtype, 0) < 0) {
            perror("Error en la recepción del mensaje!");
            exit(EXIT_FAILURE);
        }

        // Muestro la resolución del servidor
        char *respuesta = prtostr(mensaje.mdata);
        printf("Respuesta:\n\t%s\n", respuesta);
        free(respuesta);

    } while(opcionEnt != 10);

    printf("Chau!\n");
}