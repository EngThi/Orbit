#include <stdio.h>
#include <stdlib.h>

int main() {
  int tamanho;
  char *frase;

  printf("Qual o tamanho maximo da frase? ");
  scanf("%d", &tamanho);
  getchar();

  // Alocamos tamanho + 1 para garantir o espaço do '\0'
  frase = (char *)malloc((tamanho + 1) * sizeof(char));

  // BOA PRÁTICA: Sempre verifique se a alocação deu certo antes de usar!
  if (frase == NULL) {
    printf("Erro: Memoria insuficiente!\n");
    return 1; // Encerra o programa com código de erro
  }

  printf("Digite a frase: ");
  // Lemos até tamanho + 1 caracteres para aceitar o limite real digitado
  fgets(frase, tamanho + 1, stdin);

  printf("Sua frase eh: %s", frase);

  // Liberamos a memória alocada
  free(frase);
  frase =
      NULL; // Opcional: evita que o ponteiro aponte para lixo (ponteiro solto)

  return 0;
}