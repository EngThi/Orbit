#include <stdio.h>
#include <string.h>

typedef struct {
  char nome[50];
  int idade;
  float altura;
} Pessoa;

int main() {
  int i;
  Pessoa pessoa[3]; // Cria um vetor de 3 pessoas (índices 0, 1 e 2)

  // Cadastro
  for (i = 0; i < 3; i++) {
    printf("Escreva o nome da pessoa %d: ", i + 1);
    getchar(); // Limpa o caractere de nova linha (\n) deixado no buffer pelo
               // scanf anterior
    fgets(pessoa[i].nome, 50, stdin);

    pessoa[i].nome[strcspn(pessoa[i].nome, "\n")] = '\0';

    printf("Digite a idade da pessoa %d: ", i + 1);
    scanf("%d", &pessoa[i].idade);

    printf("Digite a altura da pessoa %d: ", i + 1);
    scanf("%f", &pessoa[i].altura);

    printf("\n"); // Linha em branco para separar os cadastros
  }

  // Exibição
  printf("\n--- Dados Cadastrados ---\n");
  for (i = 0; i < 3; i++) {
    printf("Pessoa %d:\n", i + 1);
    printf("Nome: %s\n", pessoa[i].nome);
    printf("Idade: %d\n", pessoa[i].idade);
    printf("Altura: %.2f\n\n", pessoa[i].altura);
  }

  return 0;
}
