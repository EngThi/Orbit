#include <stdio.h>

void doisV(int vetor[], int vetor2[], int n) {
  int i;

  for (i = 0; i < 10; i++) {
    printf("%d, ", vetor[i]);
    printf("%d, ", vetor2[i]);
  }
}

int main() {
  int vetor[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  int vetor2[] = {0, 2, 4, 6, 8, 10, 12, 14, 16, 18};

  doisV(vetor, vetor2, 10);
}