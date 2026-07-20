#include <stdio.h>

void imprimeLinha(char str[]) {
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    printf("%c\n", str[i]);
  }
}

int main() {
  char escrever[20];

  printf("Escreva para separar os caracteres: ");
  fgets(escrever, 20, stdin);

  imprimeLinha(escrever);
}