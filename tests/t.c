#include <stdio.h>

void calcularDivisao(int dividendo, int divisor, int *quociente, int *resto,
                     int *s) {
  if (divisor == 0) {
    *s = 0;
  } else {
    *quociente = dividendo / divisor;
    *resto = dividendo % divisor;
    *s = 1;
  }
}

int main() {
  int a, b, q, r, s;

  printf("Digite o dividendo: ");
  scanf("%d", &a);

  do {
    printf("Digite o divisor (diferente de zero): ");
    scanf("%d", &b);

    calcularDivisao(a, b, &q, &r, &s);

    if (s == 0) {
      printf("\nO divisor não pode ser zero. Digite um valor válido.\n\n");
    }
  } while (s == 0);

  printf("\nDivisão de %d por %d:\n", a, b);
  printf("Quociente: %d\n", q);
  printf("Resto: %d\n", r);

  return 0;
}
