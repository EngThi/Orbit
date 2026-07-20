#include <stdio.h>
#include <string.h>

int main() {

  char palavra[20];
  int i, j, tam, palind = 1;

  printf("Escreva para descobrir se e palindromo: ");
  fgets(palavra, 20, stdin);
  palavra[strlen(palavra) - 1] = '\0';
  tam = strlen(palavra);

  i = 0;
  j = tam - 1;

  while (i < j) {
    if (palavra[i] == palavra[j]) {
      i++;
      j--;
    } else {
      palind = 0;
      break;
    }
  }
  if (palind == 1) {
    printf("E palindromo!");
  } else {
    printf("Nao e palindromo...");
  }
}