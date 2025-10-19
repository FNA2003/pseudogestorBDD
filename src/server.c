#include "common.h"

int main() {
    const char *cadena = "10,216,Que onda perri, todo bien?";
    PeticionRegistro r = strtoptr(cadena);

    printf("argumento: %d\n", r.argumento);
    printf("numero_registro: %d\n", r.numero_registro);
    printf("descripcion: %s\n", r.descripcion);

    return 0;
}