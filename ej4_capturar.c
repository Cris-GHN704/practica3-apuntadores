#include <stdio.h>
#include <stdlib.h>

int *capturar(int total);
void imprimir(int *numeros, int total);

int main()
{
    int i;
    int *pNum;

    printf("Cantidad de numeros por introducir: ");
    scanf("%d", &i);

    if (i <= 0) {
        printf("La cantidad debe ser mayor que cero.\n");
        return -1;
    }

    pNum = capturar(i);

    if (pNum == NULL) {
        printf("Error no se pudo reservar la memoria\n");
        return -1;
    }

    imprimir(pNum, i);

    free(pNum);

    return 0;
}

/* reserva la memoria, captura los numeros y regresa la direccion del bloque */
int *capturar(int total)
{
    int *numeros;
    int n;

    numeros = (int *) malloc(sizeof(int) * total);

    if (numeros == NULL) {
        return NULL;
    }

    for (n = 0; n < total; n++) {
        printf("Numero %d: ", n);
        scanf("%d", numeros + n);
    }

    return numeros;
}

void imprimir(int *numeros, int total)
{
    int n;

    printf("Numeros capturados: ");

    for (n = 0; n < total; n++) {
        printf("%d ", *(numeros + n));
    }

    printf("\n");
}
