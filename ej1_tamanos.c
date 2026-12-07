#include <stdio.h>

int main()
{
    printf("=== TAMANO DE DIFERENTES TIPOS DE DATOS ===\n\n");

    printf("Tipos de datos basicos\n");
    printf("int    = %zu bytes\n", sizeof(int));
    printf("float  = %zu bytes\n", sizeof(float));
    printf("double = %zu bytes\n", sizeof(double));
    printf("char   = %zu bytes\n", sizeof(char));

    printf("\nApuntadores a esos tipos\n");
    printf("int*    = %zu bytes\n", sizeof(int*));
    printf("float*  = %zu bytes\n", sizeof(float*));
    printf("double* = %zu bytes\n", sizeof(double*));
    printf("char*   = %zu bytes\n", sizeof(char*));

    return 0;
}
