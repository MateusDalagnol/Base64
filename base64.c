#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

  char buffer[256];
  int tamanhoString = 512;
  char *string = malloc(tamanhoString);
  string[0] = '\0';
  char base64Tabela[] =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

  while (fgets(buffer, 256, stdin) != NULL) {
    if (strlen(string) + strlen(buffer) >= tamanhoString) {
      tamanhoString *= 2;
      char *temp = realloc(string, tamanhoString);
      if (temp == NULL) {
        free(string);
        return 1;
      }
      string = temp;
    }

    strcat(string, buffer);
    string[strlen(string) - 1] = (string[strlen(string) - 1] == '\n') ? '\0' : string[strlen(string) - 1];
  }

  int tamanho = strlen(string), index = 0, contador = 0;
  int padding = (tamanho % 3 == 0) ? 0 : 3 - (tamanho % 3);
  unsigned char *stringComPadding = malloc(tamanho + padding + 1);
  memset(stringComPadding, 0, tamanho + padding + 1);
  strcat(stringComPadding, string);
  for (int i = 0; i < padding; i++) {
    strcat(stringComPadding, "=");
  }

  int tamanhoComPadding = strlen(stringComPadding);
  uint8_t binario[8];
  uint8_t *stringEmBinario = malloc((tamanhoComPadding + 1) * 8);
  uint8_t hexa[6];
  char *base64 = malloc(tamanhoComPadding * 2);

  for (int i = 0; i < tamanhoComPadding; i++) {

    int asciiCode = (int)(stringComPadding[i]);
    int resto;
    for (int i = 8; i > 0; i--) {
      resto = asciiCode % 2;
      asciiCode = asciiCode / 2;
      binario[i - 1] = resto;
    }

    contador = 0;
    for (; contador < 8; index++) {
      stringEmBinario[index] = binario[contador];
      contador++;
    }
  }

  int index2 = 0;
  contador = 0;
  int contador2 = 0;
  for (int i = 0; index2 < index; index2++) {
    hexa[i] = stringEmBinario[index2];
    i++;
    contador++;

    if (contador == 6) {
      int multiplicador = 32;
      int valorDecimal = 0;
      for (int j = 0; j < 6; j++) {
        valorDecimal += multiplicador * hexa[j];
        multiplicador /= 2;
      }
      base64[contador2] = base64Tabela[valorDecimal];
      contador2++;
      contador = 0;
      i = 0;
    }
  }

  int tamanhoBase64 = strlen(base64);

  base64[contador2] = '\0';
  printf("%s", base64);

  free(string);
  free(stringEmBinario);
  free(base64);
}