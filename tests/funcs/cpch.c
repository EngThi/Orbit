#include <stdio.h>

void copy(char vetor[], char vetor2[], int tam) {
  int i;
  for (i = 0; i < tam; i++) {
    vetor2[i] = vetor[i];
    printf("%c", vetor2[i]);
  }
}

int main() {
  char vetor[20];
  char vetor2[20];
  int i, tam;

  printf("Quantas letras voce vai escrever?: ");
  scanf("%d", &tam);

  for (i = 0; i < tam; i++) {
    printf("Coloque a %dª letra: ", i + 1);
    scanf(" %c", &vetor[i]);
  }

  copy(vetor, vetor2, tam);
}