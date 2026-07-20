#include <stdio.h>

float media(float nums[], int tam) {
  float media, soma = 0;
  int i;

  for (i = 0; i < tam; i++) {
    soma += nums[i];
  }

  media = soma / tam;

  return media;
}

int main() {
  float nums[] = {1, 2, 3, 10};

  int tam = sizeof(nums) / sizeof(nums[0]);

  float resultado = media(nums, tam);

  printf("A media eh: %.2f", resultado);
}