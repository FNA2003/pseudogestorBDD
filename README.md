**NOTA:** Si se cierra el servidor, este borrará la cola de mensajes por ende, si existía algún cliente esperando o enviando un mensaje, fallarán por referencia y llamada del sistema.

> Quisiera, si es posible y no lleva mucho tiempo, dividir las librerías y agregar otras para poder delegar más responsabilidades y aislar ~ cuando se usan protocolos ~ y mejorar la legibilidad

# TODO's

1. Validar el resultado de cada crearPeticion... en src/client.c
2. Definir una interfaz común para el protocolo de comunicación al cliente y servidor (están dentro de las funciones específicas de cada enlace), para evitar tener que poner de manera implícita dentro del código como se maneja cada petición.
3. El servidor debería delegar más responsabilidades a funciones propias de este (manejo de la bdd) y a la interfaz de **(2)**.
4. Agregar mensajes más descriptivos en src/server.