#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main() {

  char texto[20];
  int i, tam;

  printf("Escreva para mudar a caixa: ");
  fgets(texto, 20, stdin);

  tam = strlen(texto);
  for (i = 0; i < tam; i++) {
    if (islower(texto[i])) {
      texto[i] = (char)toupper((unsigned char)texto[i]);
      printf("%c", texto[i]);
    } else {
      texto[i] = (char)tolower((unsigned char)texto[i]);
      printf("%c", texto[i]);
    }
  }
}