#include <stdio.h>

void suma(int x, int y, int *z);
void producto_division(int x, int y, int *producto, float *division);

int main()
{
    int a, b;
    int resultado_suma = 0;
    int resultado_producto = 0;
    float resultado_division = 0;

    printf("Teclee el primer numero: ");
    scanf("%d", &a);

    printf("Teclee el segundo numero: ");
    scanf("%d", &b);

    suma(a, b, &resultado_suma);
    producto_division(a, b, &resultado_producto, &resultado_division);

    printf("\nLa suma es %d\n", resultado_suma);
    printf("El producto es %d\n", resultado_producto);
    printf("La division es %.2f\n", resultado_division);

    return 0;
}

void suma(int x, int y, int *z)
{
    *z = x + y;
}

void producto_division(int x, int y, int *producto, float *division)
{
    *producto = x * y;

    /* se revisa el divisor porque no se puede dividir entre cero */
    if (y != 0) {
        *division = (float) x / y;
    }
    else {
        *division = 0;
        printf("No se puede dividir entre cero, la division queda en 0.\n");
    }
}
