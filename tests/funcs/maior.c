#include <stdio.h>

void zeraVetor(int vetor[], int tam) {
  int i;
  for (i = 0; i < tam; i++) {
    vetor[i] = 0;
    printf("%d, ", vetor[i]);
  }
}

int main() {
  int vetor[15];
  int i, tam;

  printf("Digite o tamanho do vetor: ");
  scanf("%d", &tam);

  for (i = 0; i < tam; i++) {
    printf("Digite o %d° numero ", i + 1);
    scanf("%d", &vetor[i]);
  }

  zeraVetor(vetor, tam);

  return 0;
}
