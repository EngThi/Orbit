#include <stdio.h>

int main() {
  int m[3][3];
  int i, j;

  // Entrada de dados
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("Digite o numero para a posicao [%d][%d]: ", i + 1, j + 1);
      scanf("%d", &m[i][j]);
    }
  }

  // Processamento (Multiplicação)
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      m[i][j] = m[i][j] * 5;
    }
  }

  // Saída de dados formatada como tabela
  printf("\nSeus numeros vezes 5:\n");
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("%d\t", m[i][j]); // \t alinha os números em colunas
    }
    printf("\n"); // Pula de linha ao final de cada linha da matriz
  }

  return 0;
}