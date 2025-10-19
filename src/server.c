#include "common.h"
#include "serverFunctions.h"
#include <signal.h>

// TODO: Che, capaz que habría que poner algún ANSI para darle colores a los
// prints de la terminal (como el primero con debug).


sig_atomic_t ejecutar = 1;
int cola_id; // Dirección de la cola de mensajes, será global para poder cerrar la escucha
void cerrarServicio(int senial);

int main() {
    FILE *ptrBdd;
    msgbuf mensaje; // Estructura que vamos a usar para comunicarnos en la cola de mensajes

    printf("Comenzando la configuración...\n");

    // Trato de asignarle las señales de finalizar al servidor
    if (signal(SIGQUIT, cerrarServicio) == SIG_ERR || 
        signal(SIGTERM, cerrarServicio) == SIG_ERR ||
        signal(SIGINT, cerrarServicio) == SIG_ERR){
            perror("Error configurando las señales de salida!");
            exit(EXIT_FAILURE);
    }

    printf("Señales configuradas!\n\tPara cerrar el servidor use 'Ctrl+C'\n");

    // Si existe la "base de datos" la trato de abrir en modo escritura y lectura
    // Si no, la creo y la abro en este mismo modo (NOTA; No se abre en modo w+b por
    // defecto, pués, si el archivo existe, lo "truncará").
    ptrBdd = fopen("db.bin", "r+b");
    if (ptrBdd == NULL && errno == ENOENT) {
        ptrBdd = fopen("db.bin", "w+b");
        inicializarBdd(ptrBdd); // Da igual si el open anterior no nos dá un puntero, esta función lo valida antes de ejecutar
    }
    if (ptrBdd == NULL) {
        perror("Error al abrir la base de datos");
        exit(EXIT_FAILURE);
    }
    printf("Base de datos existente y lista!\n");

    // Trato de obtener el identificador de la cola de mensajes o retorno si no pude
    if ((cola_id = obtenerColaMensajes()) < 0) {
        perror("Error al tratar de abrir y/o crear la cola de mensajes!");
        fclose(ptrBdd);
        exit(EXIT_FAILURE);
    }
    printf("Cola de mensajes preparada!\n");

    // Bucle 'infinito' para atender los pedidos de los clientes
    while(ejecutar) {
        printf("Esperando mensajes...\n");

        // Trato de escuchar un mensaje en la message queue
        // Si hay un error de lectura, dejamos de leer
        // Si el error no es por msqid inválido, cola borrada ó, 
        // recepción de señal del system en espera, muestro el mensaje de error
        if (msgrcv(cola_id, &mensaje, sizeof(msgbuf), SERV_TYPE, 0) < 0 && errno != EINVAL && errno != EIDRM && errno != EINTR) {
            perror("Error en la lectura de mensajes");
            break;
        } else if (errno == EINVAL)
            break;

        // Preparamos la devolución del mensaje, el pid dado por el cliente será el tipo de envío
        mensaje.mtype = mensaje.mdata.argumento;
        
        switch (interpretarQuery(&mensaje.mdata))
        {
        case PETICION_BORRAR:
            // TODO
            break;
        case PETICION_CREAR:
            // TODO
            break;
        case PETICION_ESCRIBIR:
            // TODO
            break;
        case PETICION_LEER:
            // TODO
            break;

        case PETICION_INVALIDA:
        default:
            // Retornaría error
            break;
        }

        // Envio el mensaje ya modificado con la información de la query
        // Nota; no agrego validación de envío por la recepción me es indiferente
        msgsnd(cola_id, &mensaje, sizeof(msgbuf), 0);
    }

    
    fclose(ptrBdd); // TODO: Agregar validación?

    return EXIT_SUCCESS;
}


void cerrarServicio(int senial) {
    printf("\nCerrando servicio...\n");
    
    ejecutar = 0;

    // El servidor, al ser 1 (contra N clientes), tratará de eliminar la cola
    // de mensajes como buena práctica
    if (msgctl(cola_id, IPC_RMID, NULL) < 0)
        perror("Error al tratar de borrar la cola de mensajes");
    // Y, además, invalido la dirección de la cola por si no se pudo borrar la cola de mensajes
    // Asi no puede ser usada
    cola_id = -1;

    // Ignoramos las siguientes llamadas, pues, debemos terminar la iteración
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTERM, SIG_IGN);
    signal(SIGINT, SIG_IGN);
}