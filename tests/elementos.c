#include <stdio.h>

int somaPrimeiros(int vetor[], int num) {
  int i, soma = 0;
  for (i = 0; i < num; i++) {
    soma += vetor[i];
  }
  return soma;
}

int main() {
  int vetor[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  int num = 5;
  int resultado;

  resultado = somaPrimeiros(vetor, num);
  printf("A soma dos %d primeiros termos e: %d\n", num, resultado);

  return 0;
}
