#include <signal.h>
#include "common.h"
#include "loks.h"
#include "serverFunctions.h"

// TODO: Che, capaz que habría que poner algún ANSI para darle colores a los
// prints de la terminal (como el primero con debug).


int cola_id; // Dirección de la cola de mensajes, será global para poder cerrar la escucha
sig_atomic_t ejecutar = 1;
void cerrarServicio(int senial);

int main() {
    FILE *ptrBdd;
    msgbuf mensaje; // Estructura que vamos a usar para comunicarnos en la cola de mensajes
    Lock *inicioListaLockeo = NULL;

    printf("Comenzando la configuración...\n");

    // Trato de asignarle las señales de finalizar al servidor
    if (signal(SIGQUIT, cerrarServicio) == SIG_ERR || 
        signal(SIGTERM, cerrarServicio) == SIG_ERR ||
        signal(SIGINT, cerrarServicio) == SIG_ERR){
            perror("Error configurando las señales de salida!");
            exit(EXIT_FAILURE);
    }
    printf("Señales configuradas!\n\tPara cerrar el servidor use 'Ctrl+C'\n");

    // Si existe la "base de datos" la trato de abrir en modo lectura y escritura
    // Si no, la creo y la abro en este mismo modo (NOTA; No se abre en modo w+b por
    // defecto, pués, si el archivo existe, lo "truncará").
    ptrBdd = fopen("db.bin", "r+b");
    if (ptrBdd == NULL && errno == ENOENT) {
        printf("No existe la base de datos, creandola...\n");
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
    

    printf("Esperando mensajes...\n");
    // Bucle 'infinito' para atender los pedidos de los clientes
    while(ejecutar) {

        // Trato de escuchar un mensaje en la message queue
        // Si hay un error de lectura, dejamos de leer
        // Si el error no es por msqid inválido, cola borrada ó, 
        // recepción de señal del system en espera, muestro el mensaje de error
        if (msgrcv(cola_id, &mensaje, sizeof(PeticionRegistro), SERV_TYPE, 0) < 0 && errno != EINVAL && errno != EIDRM && errno != EINTR) {
            perror("Error en la lectura de mensajes");
            break;
        } else if (errno == EINVAL || errno == EIDRM || errno == EINTR) break;

        // Cada petición que se recibe la muestro en pantalla como un string
        char *peticionStr = prtostr(mensaje.mdata);
        printf("|- Mensaje recibido:\n\t%s\n", peticionStr);
        free(peticionStr);

        // Preparamos la devolución del mensaje, el pid dado
        // por el cliente (en el argumento de msgbuf::mdata(PeticionRegistro)::argumento)
        // será el tipo de envío
        mensaje.mtype = mensaje.mdata.argumento;
        
        // Buffer para almacenar mensaje de retorno
        const char *mensajeEstado;
        // Almacenar estado de retorno
        long temp;
        // Variable para saber quien lockeo este registro
        pid_t lockeo = registroAsignado(inicioListaLockeo, mensaje.mdata.numero_registro);

        // Si alguien lockeo este registro y, es este usuario le permitimos
        // Pero, si no hubo lockeo, se permite la query
        if (lockeo < 0 || (mensaje.mtype == lockeo && lockeo >= 0)) {
            switch (interpretarQuery(&mensaje.mdata))
            {
            case PETICION_BORRAR:
                temp = borrarRegistro(ptrBdd, mensaje.mdata.numero_registro);
                // Damos un mensaje según los posibles retornos
                mensajeEstado = (temp < 0)? "El registro %d está vacío" :
                                (temp > 0)? "Error interno al borrar el registro %d" :
                                            "Registro %d borrado!";            
                // Guardamos en el mensaje a retornar el mensaje de estado
                sprintf(mensaje.mdata.descripcion, mensajeEstado, mensaje.mdata.numero_registro);
                // Por último, el argumento exigue retorno según si hay o no error
                // Con 1 => Éxito, 0 => Error
                mensaje.mdata.argumento = temp == 0;
                break;
            case PETICION_CREAR:
                temp = crearRegistro(ptrBdd, mensaje.mdata.descripcion);
                // Si se creó se deja la descripción y se da el estado de éxito + numero de registro
                // Sino, se avisa del error
                if (temp <= 0) {
                    mensajeEstado = "Error interno en la alta del registro";
                    strcpy(mensaje.mdata.descripcion, mensajeEstado);
                    mensaje.mdata.argumento = 0;
                } else {
                    mensaje.mdata.numero_registro = temp;
                    mensaje.mdata.argumento = 1;
                }
                break;
            case PETICION_ESCRIBIR:
                temp = escribirRegistro(ptrBdd, mensaje.mdata.numero_registro, mensaje.mdata.descripcion);
                mensajeEstado = (temp < 0)? "El registro %d está ocupado":
                                (temp > 0)? "Error interno al escribir en %d":
                                mensaje.mdata.descripcion;
                // Copio el mensaje, en caso de que la cadena auxiliar sea la copia de este, no copiará el formato
                sprintf(mensaje.mdata.descripcion, mensajeEstado, mensaje.mdata.numero_registro);
                mensaje.mdata.argumento = temp == 0;
                break;
            case PETICION_LEER:
                temp = leerRegistro(ptrBdd, mensaje.mdata.numero_registro, mensaje.mdata.descripcion);
                mensajeEstado = (temp < 0)? "El registro %d está vacio":
                                (temp > 0)? "Error interno al leer en %d":
                                mensaje.mdata.descripcion; // leerRegistro ya guarda en la cadena el valor leido

                sprintf(mensaje.mdata.descripcion, mensajeEstado, mensaje.mdata.numero_registro);
                mensaje.mdata.argumento = temp == 0;
                break;
            
            case PETICION_LOCK:
                if (lockeo >= 0) { // Ya hay un lock
                    mensajeEstado = "Ya lockeaste el registro %d";
                    mensaje.mdata.argumento = 0;
                } else { // Registro sin lock, se pide lockear
                    temp = crearLock(&inicioListaLockeo, mensaje.mtype, mensaje.mdata.numero_registro);
                    mensajeEstado = (temp >= 0)? "Se lockeo el registro %d":
                                                 "Error interno al tratar de lockear %d";
                    mensaje.mdata.argumento = temp >= 0;
                }
                sprintf(mensaje.mdata.descripcion, mensajeEstado, mensaje.mdata.numero_registro);
                break;

            case PETICION_UNLOCK:
                if (lockeo < 0) { // No hay un lock
                    mensajeEstado = "No hay ningún lock en el registro %d";
                    mensaje.mdata.argumento = 0;
                } else { // Registro lockeado, se pide desbloquear
                    temp = mensaje.mdata.numero_registro;
                    temp = borrarLock(&inicioListaLockeo, NULL, &temp);
                    mensajeEstado = (temp >= 0)? "Se desbloqueó el registro %d":
                                                 "Error interno al tratar de desbloquear %d";
                    mensaje.mdata.argumento = temp >= 0;
                }
                sprintf(mensaje.mdata.descripcion, mensajeEstado, mensaje.mdata.numero_registro);
                break;

            case PETICION_INVALIDA:
            default:
                mensaje.mdata.argumento = 0;
                strcpy(mensaje.mdata.descripcion, "Petición inválida, o no reconocida!\0");
                break;
            }
        } else { // No tiene acceso a ese registro, pues se halla lockeado
            mensaje.mdata.argumento = 0;
            sprintf(mensaje.mdata.descripcion, "Registro %d lockeado por pid: %ld", mensaje.mdata.numero_registro, mensaje.mtype);
        }

        // Envio el mensaje ya modificado con la información de la query
        // Nota; no agrego validación de envío por la recepción me es indiferente
        msgsnd(cola_id, &mensaje, sizeof(PeticionRegistro), 0);
    }

    // Limpieza
    limpiarCadena(&inicioListaLockeo);
    fclose(ptrBdd);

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