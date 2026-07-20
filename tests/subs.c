#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main() {
  char texto[20];
  char letra, troca, escolha;
  int tam, i;

  printf("Escreva algo aqui: ");
  fgets(texto, 20, stdin);
  texto[strlen(texto) - 1] = '\0';
  tam = strlen(texto);

  // escolhe entre caracter aleatorio ou usuario escolhe
  printf("Voce deseja escolher o caractere a ser alterado S/N? ");
  scanf(" %c", &escolha);
  // desnecessario if ((char)toupper(escolha) == 'S')
  if (toupper(escolha) == 'S') {
    printf("Qual caractere voce quer trocar? ");
    scanf(" %c", &troca);
  } else {

    troca = texto[tam / 2];
  }
  printf("Escreva uma letra para trocar: ");
  scanf(" %c", &letra);
  for (i = 0; i < tam; i++) {
    if (texto[i] == troca) {
      texto[i] = letra;
    }
  }
  printf("%s", texto);
}