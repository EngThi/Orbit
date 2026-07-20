#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int id;
  int velocidade;
} Competidor;

void superiorCem(Competidor *lista, int tamanho) {
  printf("\n--- Pilotos de Elite ---\n");
  for (int i = 0; i < tamanho; i++) {
    if (lista[i].velocidade >= 100) {
      printf("O competidor %d eh elite!\n", lista[i].id);
    }
  }
}

int main() {
  Competidor *qtd;
  int i, n;

  printf("Quantos sao os competidores? ");
  scanf("%d", &n);

  qtd = (Competidor *)malloc(n * sizeof(Competidor));

  if (qtd == NULL) {
    printf("Erro ao alocar memoria!\n");
    return 1;
  }

  for (i = 0; i < n; i++) {
    printf("Digite o ID do %d° competidor: ", i + 1);
    scanf("%d", &qtd[i].id);

    printf("Agora digite a velocidade do competidor %d: ", qtd[i].id);
    scanf("%d", &qtd[i].velocidade);
  }

  // Chamando a função para verificar os competidores elite
  superiorCem(qtd, n);

  // Liberando a memória alocada
  free(qtd);

  return 0;
}