#include <stdio.h>
#include <stdlib.h>

int *capturar_conjunto(int n);
int *interseccion(int *c1, int *c2, int n_c1, int n_c2, int *total_intersecta);
void imprimir_conjunto(int *conjunto, int n);
int pertenece(int elemento, int *conjunto, int n);

int main()
{
    int *c1, *c2, *c_interseccion;
    int n_c1, n_c2;
    int total_intersecta = 0;

    printf("Cuantos elementos tiene el conjunto A: ");
    scanf("%d", &n_c1);

    if (n_c1 <= 0) {
        printf("La cantidad debe ser mayor que cero.\n");
        return -1;
    }

    printf("Capture los elementos del conjunto A\n");
    c1 = capturar_conjunto(n_c1);

    if (c1 == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        return -1;
    }

    printf("Cuantos elementos tiene el conjunto B: ");
    scanf("%d", &n_c2);

    if (n_c2 <= 0) {
        printf("La cantidad debe ser mayor que cero.\n");
        free(c1);
        return -1;
    }

    printf("Capture los elementos del conjunto B\n");
    c2 = capturar_conjunto(n_c2);

    if (c2 == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        free(c1);
        return -1;
    }

    c_interseccion = interseccion(c1, c2, n_c1, n_c2, &total_intersecta);

    if (c_interseccion == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        free(c1);
        free(c2);
        return -1;
    }

    printf("\n");
    printf("A = ");
    imprimir_conjunto(c1, n_c1);

    printf("B = ");
    imprimir_conjunto(c2, n_c2);

    printf("A n B = ");
    imprimir_conjunto(c_interseccion, total_intersecta);

    free(c1);
    free(c2);
    free(c_interseccion);

    return 0;
}

/* reserva el espacio, captura los elementos y regresa la direccion del bloque */
int *capturar_conjunto(int n)
{
    int *conjunto;
    int i;

    conjunto = (int *) malloc(sizeof(int) * n);

    if (conjunto == NULL) {
        return NULL;
    }

    for (i = 0; i < n; i++) {
        printf("Elemento %d: ", i);
        scanf("%d", conjunto + i);
    }

    return conjunto;
}

int pertenece(int elemento, int *conjunto, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*(conjunto + i) == elemento) {
            return 1;
        }
    }

    return 0;
}

int *interseccion(int *c1, int *c2, int n_c1, int n_c2, int *total_intersecta)
{
    int *resultado;
    int menor;
    int i;

    /* la interseccion no puede tener mas elementos que el conjunto mas pequeno */
    if (n_c1 < n_c2) {
        menor = n_c1;
    }
    else {
        menor = n_c2;
    }

    resultado = (int *) malloc(sizeof(int) * menor);

    if (resultado == NULL) {
        return NULL;
    }

    *total_intersecta = 0;

    for (i = 0; i < n_c1; i++) {
        /* el segundo pertenece evita repetir un elemento que ya se guardo */
        if (pertenece(*(c1 + i), c2, n_c2) == 1 &&
            pertenece(*(c1 + i), resultado, *total_intersecta) == 0) {
            *(resultado + *total_intersecta) = *(c1 + i);
            *total_intersecta = *total_intersecta + 1;
        }
    }

    return resultado;
}

void imprimir_conjunto(int *conjunto, int n)
{
    int i;

    printf("{ ");

    for (i = 0; i < n; i++) {
        printf("%d ", *(conjunto + i));
    }

    printf("}\n");
}
