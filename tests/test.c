#include <stdio.h>

int dobro(int x);

int main() {
  int valor = 20;
  int resultado;

  resultado = dobro(valor);
  printf("%d", resultado);

  return 0;
}

int dobro(int x) { return x * 2; }