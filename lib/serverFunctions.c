#include "serverFunctions.h"

/*
 * TODO: En cada función que se haga un fseek, fwrite, etc
 * debemos almacenar la posición apuntada antes de la ejecución para,
 * al retornar, que el puntero esté sobre la posición original.
 */

// Función local para saber cuantos registros tiene la bdd
static long cantidadRegistros(FILE *bdd) {
    if (bdd == NULL) return -1;

    long registros;

    if (fseek(bdd, 0, SEEK_END) != 0) return -2;
    if ((registros = ftell(bdd)) < 0) return -3;

    registros = registros / sizeof(Registro);

    return registros;
}

int inicializarBdd(FILE *bdd) {
    // Validación de existencia de puntero
    if (bdd == NULL) return 1;

    // Defino un registro vacio para rellenar la "base de datos"
    Registro registroVacio;

    registroVacio.estado = LIBRE;
    memset(&registroVacio.descripcion, 0, MESSAGE_SIZE);
    
    // Vamos al inicio del archivo para escribir desde ahi
    if (fseek(bdd, 0, SEEK_SET) != 0) return 2;

    /* Después de varias pruebas, la mejor forma de almacenar varios registros, es de a uno
    desconozco por que pero, corrompe registroVacio si hago muchos de golpe*/
    for (int i = 0; i < REGISTROS_INICIALES; i++)
        if (fwrite(&registroVacio, sizeof(Registro), 1, bdd) != 1) return 3;

    return 0;
}

long crearRegistro(FILE *bdd, char entrada[MESSAGE_SIZE]) {
    if (bdd == NULL || entrada == NULL) return -1;

    long nRegistro;
    Registro registroNuevo;

    // Obtenemos el número del registro a crear
    if ((nRegistro = cantidadRegistros(bdd)) < 0) return -2;
    
    nRegistro++;

    // Inicializamos el registro nuevo
    registroNuevo.estado = OCUPADO;
    strcpy(registroNuevo.descripcion, entrada);

    // Vamos al EOF para tratar de dar de alta el nuevo registro
    if (fseek(bdd, 0, SEEK_END) != 0) return -3;
    if (fwrite(&registroNuevo, sizeof(registroNuevo), 1, bdd) != 1) return -4;

    return nRegistro;
}

long leerRegistro(FILE *bdd, const long numeroRegistro, char lectura[MESSAGE_SIZE]) {
    // Validación de parámetros
    if (bdd == NULL || lectura == NULL || numeroRegistro <= 0) return 1;

    Registro valor;

    // Obtenemos el número de registros para validar si se halla en el rango el registro pedido
    if (numeroRegistro > cantidadRegistros(bdd)) return 2;

    // Nos movemos desde el inicio al registro que se quiere leer
    if (fseek(bdd, sizeof(Registro) * (numeroRegistro - 1), SEEK_SET) != 0) return 3;
    // Y, tratamos de leer el registro
    if (fread(&valor, sizeof(Registro), 1, bdd) != 1) return 4;

    // Verificamos si el registro no 'existe'
    if (valor.estado != OCUPADO) return -1;

    // Luego, copiamos el valor del registro a la string del parámetro de entrada
    strcpy(lectura, valor.descripcion);

    return 0;
}

long borrarRegistro(FILE *bdd, const long numeroRegistro) {
    if (bdd == NULL || numeroRegistro <= 0) return 1;

    Registro registroABorrar;

    // 'Cierro' el conjunto aceptado de antes: Numero de registro [0; +Inf]
    if (numeroRegistro > cantidadRegistros(bdd)) return 2;

    // Voy al registro y lo leo
    if (fseek(bdd, sizeof(Registro) * (numeroRegistro - 1), SEEK_SET) != 0) return 3;
    if (fread(&registroABorrar, sizeof(Registro), 1, bdd) != 1) return 4;

    // Error transaccional, no podemos borrar un registro vacio/libre
    if (registroABorrar.estado != OCUPADO) return -1;

    // Unicamente alteramos el estado del registro, no su contenido
    registroABorrar.estado = BORRADO;

    // Ahora, ya con el registro en estado borrado, volvemos a posicionarnos en su
    // dirección en el archivo y, lo guardamos
    if (fseek(bdd, sizeof(Registro) * (numeroRegistro - 1), SEEK_SET) != 0) return 5;
    if (fwrite(&registroABorrar, sizeof(Registro), 1, bdd) != 1) return 6;

    // Éxito
    return 0;
}

long escribirRegistro(FILE *bdd, int nRegistro, char valor[MESSAGE_SIZE]) {
    // Validación inicial de parámetros
    if (bdd == NULL || nRegistro <= 0 || valor == NULL) return 1;

    Registro registroNuevo;

    // Validación de rango
    if (nRegistro > cantidadRegistros(bdd)) return 2;

    // Antes de escribir el registro, veo que contenía antes
    if (fseek(bdd, sizeof(Registro) * (nRegistro - 1), SEEK_SET) != 0) return 3;
    if (fread(&registroNuevo, sizeof(Registro), 1, bdd) != 1) return 4;

    // No podemos escribir sobre un registro ocupado
    if (registroNuevo.estado == OCUPADO) return -1;

    // Preparamos el nuevo registro
    strcpy(registroNuevo.descripcion, valor);
    registroNuevo.estado = OCUPADO;

    // Nos volvemos a la posición del registro a escribir
    if (fseek(bdd, sizeof(Registro) * (nRegistro - 1), SEEK_SET) != 0) return 5;
    if (fwrite(&registroNuevo, sizeof(Registro), 1, bdd) != 1) return 6;

    // Éxito
    return 0;
}

enum TipoPeticion interpretarQuery(PeticionRegistro *p) {
    if (p == NULL) return PETICION_INVALIDA;

    // Acá verificamos dos cosas, si la petición es de lectura, y, si es válida
    if ((strncmp(p->descripcion, "leer", 4) == 0) && p->numero_registro > 0)
        return PETICION_LEER;
    
    // Misma pero para borrar
    if ((strncmp(p->descripcion, "borrar", 6) == 0) && p->numero_registro > 0)
        return PETICION_BORRAR;
    
    // Crear nuevo registro
    if (p->numero_registro == -1 && strlen(p->descripcion) > 0)
        return PETICION_CREAR;
    
    // Se quiere escribir en un registro
    if (p->numero_registro > 0 && (strlen(p->descripcion) > 0))
        return PETICION_ESCRIBIR;

    // Se quiere lockear un registro
    if ((strncmp(p->descripcion, "lock", 4)) == 0 && p->numero_registro > 0)
        return PETICION_LOCK;
    
    if ((strncmp(p->descripcion, "unlock", 6)) == 0 && p->numero_registro > 0)
        return PETICION_UNLOCK;

    // Y bueno, ya si todo falla, considero que la petición fué inválida
    return PETICION_INVALIDA;
}