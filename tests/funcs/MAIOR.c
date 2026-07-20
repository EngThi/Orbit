#include <stdio.h>

int maiorN(int nums[5], int tam) {

  int i, maior = nums[0];
  for (i = 1; i < tam; i++) {
    if (nums[i] > maior) {
      maior = nums[i];
    }
  }
  return maior;
}

int main() {
  int i, tam = 5;
  int nums[5];

  for (i = 0; i < 5; i++) {
    printf("Digite o %d° numero: ", i + 1);
    scanf("%d", &nums[i]);
  }

  int maior = maiorN(nums, tam);

  printf("O maior numero eh: %d\n", maior);
}