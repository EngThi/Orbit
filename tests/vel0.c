#include <stdio.h>

// O parâmetro 'resultado' agora é um ponteiro (int *resultado)
// Isso permite que a função escreva diretamente na variável do main
void calcularDiferenca(int v1, int v2, int *resultado) {
  *resultado = v1 - v2;
  if (*resultado < 0) {
    *resultado = *resultado * -1;
  }
}

int main() {
  int v1 = 80, v2 = 100, dif;

  // Passamos o endereço de 'dif' usando o operador &
  calcularDiferenca(v1, v2, &dif);

  printf("\nDiferenca: %d km/h\n", dif);
  return 0;
}