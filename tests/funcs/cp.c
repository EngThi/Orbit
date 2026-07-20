#include <stdio.h>

void copia(int vetor[], int vetor2[], int tam) {
  int i, j;

  for (i = tam - 1, j = 0; i >= 0; i--, j++) {
    vetor2[j] = vetor[i];
  }
}

int main() {
  int vetor[30];
  int vetor2[30];
  int i, tam;

  printf("Quantos numeros vc vai digitar?: ");
  scanf("%d", &tam);

  for (i = 0; i < tam; i++) {
    printf("Digite o %d° numero: ", i + 1);
    scanf("%d", &vetor[i]);
  }

  copia(vetor, vetor2, tam);

  printf("Vetor copiado:\n");
  for (i = 0; i < tam; i++) {
    printf("%d ", vetor2[i]);
  }

  return 0;
}