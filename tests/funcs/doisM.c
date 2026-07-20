#include <stdio.h>

int main() {

  int nums[5];
  int nums2[5];
  int intercalado[10];

  int i;

  for (i = 0; i < 5; i++) {
    printf("Digite numero: ");
    scanf("%d", &nums[i]);
  }

  for (i = 0; i < 5; i++) {
    printf("Digite numero: ");
    scanf("%d", &nums2[i]);
  }

  /*for (i = 0; i < 10; i++) {
    if (i % 2 == 0) {
      intercalado[i] = nums[i / 2];
    } else {
      intercalado[i] = nums2[i / 2];
    }
  }*/

  int k = 0;

  for (i = 0; i < 5; i++) {
    intercalado[k++] = nums[i];
    intercalado[k++] = nums2[i];
  }

  printf("O vetor novo:\n");

  for (i = 0; i < 10; i++) {
    printf("%d ", intercalado[i]);
  }

  return 0;
}