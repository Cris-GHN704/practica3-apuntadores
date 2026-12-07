#include <stdio.h>
#include <stdlib.h>

int *capturar_conjunto(int n);
int *union_conjuntos(int *c1, int *c2, int n_c1, int n_c2);
void imprimir_conjunto(int *conjunto, int n);
int pertenece(int elemento, int *conjunto, int n);
int total_union(int *c1, int *c2, int n_c1, int n_c2);

int main()
{
    int *c1, *c2, *c_union;
    int n_c1, n_c2;
    int total;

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

    c_union = union_conjuntos(c1, c2, n_c1, n_c2);

    if (c_union == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        free(c1);
        free(c2);
        return -1;
    }

    total = total_union(c1, c2, n_c1, n_c2);

    printf("\n");
    printf("A = ");
    imprimir_conjunto(c1, n_c1);

    printf("B = ");
    imprimir_conjunto(c2, n_c2);

    printf("A U B = ");
    imprimir_conjunto(c_union, total);

    free(c1);
    free(c2);
    free(c_union);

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

int *union_conjuntos(int *c1, int *c2, int n_c1, int n_c2)
{
    int *resultado;
    int total = 0;
    int i;

    /* en el peor caso no se repite ningun elemento */
    resultado = (int *) malloc(sizeof(int) * (n_c1 + n_c2));

    if (resultado == NULL) {
        return NULL;
    }

    for (i = 0; i < n_c1; i++) {
        if (pertenece(*(c1 + i), resultado, total) == 0) {
            *(resultado + total) = *(c1 + i);
            total++;
        }
    }

    for (i = 0; i < n_c2; i++) {
        if (pertenece(*(c2 + i), resultado, total) == 0) {
            *(resultado + total) = *(c2 + i);
            total++;
        }
    }

    return resultado;
}

/* cuenta los elementos distintos de la union; main necesita el dato
   para saber cuantos imprimir */
int total_union(int *c1, int *c2, int n_c1, int n_c2)
{
    int total = 0;
    int i;

    for (i = 0; i < n_c1; i++) {
        if (pertenece(*(c1 + i), c1, i) == 0) {
            total++;
        }
    }

    for (i = 0; i < n_c2; i++) {
        if (pertenece(*(c2 + i), c1, n_c1) == 0 &&
            pertenece(*(c2 + i), c2, i) == 0) {
            total++;
        }
    }

    return total;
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
