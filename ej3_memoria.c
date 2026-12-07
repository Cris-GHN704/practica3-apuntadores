#include <stdio.h>
#include <stdlib.h>

void imprime(int *datos, int n);

int main()
{
    int *arr;
    int *arr_calloc;
    int *temporal;

    /* malloc no inicializa la memoria: su contenido es indeterminado */
    arr = (int *) malloc(5 * sizeof(int));

    if (arr == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        return -1;
    }

    printf("Con malloc: 5 enteros sin inicializar\n");
    imprime(arr, 5);

    /* calloc si inicializa la memoria en cero */
    arr_calloc = (int *) calloc(5, sizeof(int));

    if (arr_calloc == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        free(arr);
        return -1;
    }

    printf("\nCon calloc: 5 enteros inicializados en cero\n");
    imprime(arr_calloc, 5);

    /* realloc cambia el tamano conservando los datos que ya estaban */
    arr[0] = 10;
    arr[1] = 20;

    temporal = (int *) realloc(arr, 50 * sizeof(int));

    if (temporal == NULL) {
        printf("Error no se pudo redimensionar la memoria\n");
        free(arr);
        free(arr_calloc);
        return -1;
    }

    arr = temporal;

    printf("\nCon realloc: el arreglo de malloc ahora tiene 50 posiciones\n");
    printf("Los primeros 2 elementos se conservaron:\n");
    imprime(arr, 5);

    free(arr);
    free(arr_calloc);

    return 0;
}

void imprime(int *datos, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        printf("Valor %d: %d \n", i + 1, *datos);
        datos++;
    }
}
