#include <stdio.h>

void zerar(int nums[3][3], int tam) {
  int i, j;
  for (i = 0; i < tam; i++) {
    for (j = 0; j < tam; j++) {
      printf("%d ", nums[i][j]);
    }
  }
}

int main() {
  int nums[3][3];
  int i, j, tam = 3;

  for (i = 0; i < tam; i++) {

    for (j = 0; j < tam; j++) {
      printf("Digite o %d numero: ", i + 1);
      scanf("%d", &nums[i][j]);
    }
  }
  zerar(nums, tam);
}