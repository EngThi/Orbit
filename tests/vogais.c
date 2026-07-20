#include <ctype.h>
#include <stdio.h>
#include <string.h>

int contaVogais(char str[]);

int main() {
  char texto[100];
  int resultado;

  printf("Digite uma frase: ");
  fgets(texto, 100, stdin);

  texto[strlen(texto) - 1] = '\0';

  resultado = contaVogais(texto);

  printf("Quantidade de vogais: %d\n", resultado);

  return 0;
}

int contaVogais(char str[]) {
  int i;
  int qtd = 0;

  for (i = 0; str[i] != '\0'; i++) {
    if (toupper(str[i]) == 'A' || toupper(str[i]) == 'E' ||
        toupper(str[i]) == 'I' || toupper(str[i]) == 'O' ||
        toupper(str[i]) == 'U') {
      qtd++;
    }
  }

  return qtd;
}
