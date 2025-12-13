# Sistema Cliente–Servidor con Message Queues

> **NOTA IMPORTANTE:**  
> Si el servidor se cierra, la cola de mensajes se elimina.  
> Cualquier cliente que esté esperando una respuesta o intentando enviar un mensaje fallará por error de referencia o llamada al sistema.


## Descripción general

Este repositorio implementa un **sistema cliente–servidor utilizando colas de mensajes System V (IPC)** para realizar operaciones sobre una base de datos simple persistida en un archivo binario.

El sistema permite a múltiples clientes enviar peticiones al servidor para:

- Leer registros
- Borrar registros
- Escribir registros existentes
- Crear nuevos registros
- Lockear registros
- Desbloquear registros

Cada cliente envía su petición a una cola de mensajes común, y el servidor responde utilizando como tipo de mensaje (`mtype`) el **PID del proceso cliente**, permitiendo así direccionar la respuesta.

## Arquitectura general

El sistema se divide conceptualmente en cuatro bloques principales:

### 1. Cliente

El cliente:
- Interactúa con el usuario (menú por consola).
- Construye una petición (`PeticionRegistro`) siguiendo el protocolo establecido.
- Envía la petición al servidor usando una cola de mensajes.
- Espera la respuesta del servidor usando su PID como tipo de mensaje.
- Muestra la respuesta recibida.

Las funciones encargadas de construir las peticiones se encuentran en `lib/clientFunctions.c`.

### 2. Servidor

El servidor es responsable de:
- Recibir peticiones de los clientes desde la cola de mensajes.
- Interpretar el tipo de operación solicitada.
- Ejecutar la operación correspondiente sobre la base de datos.
- Gestionar locks sobre los registros.
- Enviar una respuesta al cliente solicitante.

> **Nota:** Actualmente el archivo `src/server.c` es un esqueleto que replica el flujo del cliente.  
> La lógica del servidor real está pensada para delegarse en funciones específicas y no interactuar directamente con el usuario.


### 3. Protocolo de comunicación

La comunicación se realiza mediante una estructura compartida entre cliente y servidor:

```c
typedef struct PeticionRegistro {
    int argumento;            // PID del cliente o valor de retorno
    int numero_registro;      // Número de registro (1..N)
    char descripcion[100];   // Acción o contenido, según el tipo de petición
} PeticionRegistro;
```

* El cliente envía las peticiones con `mtype = SERV_TYPE`.
* El servidor responde con `mtype = PID del cliente`.
* El significado de los campos depende del tipo de operación solicitada.

Actualmente, el tipo de petición se infiere a partir del contenido del campo `descripcion` y del valor de `numero_registro`.


### 4. Base de datos y locks

#### Base de datos

* La base de datos se almacena en un archivo binario.
* Cada registro posee:

  * Un estado (`LIBRE`, `OCUPADO`, `BORRADO`)
  * Una descripción de texto.
* Al inicializarse, se crean `REGISTROS_INICIALES` registros libres.

Las operaciones sobre la base de datos se implementan en `lib/serverFunctions.c`.

#### Locks

Para evitar accesos conflictivos:

* Se implementa un sistema de locks en memoria dinámica, es decir, los locks son efectivos en run-time del servidor.
* Los locks se almacenan en una lista simplemente enlazada.
* Cada lock asocia un `PID` con un número de registro.

La lógica de locks se encuentra en `lib/loks.c`.

## Estructura del proyecto

```text
.
├── src
│   ├── client.c              # Cliente (interfaz y envío de peticiones)
│   └── server.c              # Esqueleto del servidor
│
├── lib
│   ├── common.c / common.h   # Definiciones compartidas y utilidades
│   ├── clientFunctions.c/h   # Construcción de peticiones del cliente
│   ├── serverFunctions.c/h   # Operaciones sobre la base de datos
│   ├── loks.c / loks.h       # Gestión de locks
│
├── Makefile
└── README.md
```

## Compilación

Para compilar el cliente y el servidor:

```bash
make
```

Los ejecutables se generan en el directorio `build/`:

* `build/client.out`
* `build/server.out`

## TODO / Mejoras pendientes

1. Validar el valor de retorno de todas las funciones `crearPeticion*` en `src/client.c`.
2. Definir una **interfaz de protocolo común y explícita** para cliente y servidor, evitando inferencias implícitas a partir de strings (Posible necesidad de migrar a `C++`).
3. Delegar correctamente las responsabilidades del servidor (Nuevamente, talvez sea necesario el *Encapsulamiento* de `C++`):
   * Recepción y envío de mensajes.
   * Interpretación de peticiones.
   * Acceso a la base de datos.
   * Gestión de locks.
4. Agregar mensajes de error más descriptivos en el servidor.

## Notas finales

Este proyecto tiene como objetivo principal **practicar comunicación entre procesos, diseño de protocolos simples y separación de responsabilidades en C**, utilizando herramientas clásicas de sistemas operativos como colas de mensajes System V.

**No** está pensado como un sistema concurrente robusto ni como un producto final, sino como una base extensible para futuras mejoras y refactorizaciones.