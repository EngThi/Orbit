#include <stdio.h>
#include <string.h>

int contarCarac(char texto[], char antigo, char novo) {
  int i, qtd = 0;

  for (i = 0; texto[i] != '\0'; i++) {
    if (texto[i] == antigo) {
      qtd++;
      texto[i] = novo;
    }
  }

  return qtd;
}

int main() {
  char texto[20];
  char antigo, novo;
  int qtd;

  printf("Escreva algo aqui: ");
  fgets(texto, 20, stdin);

  texto[strlen(texto) - 1] = '\0';

  printf("Escreva um caractere: ");
  scanf(" %c", &antigo);

  qtd = contarCarac(texto, antigo, novo);

  printf("Agora escreva o caractere para substituir: ");
  scanf(" %c", &novo);

  if (qtd == 1) {
    printf("O caractere '%c' aparece %d vez\n", antigo, qtd);
  } else {
    printf("O caractere '%c' aparece %d vezes\n", antigo, qtd);
  }

  printf("O novo texto e: %s", texto);
  return 0;
}