#include "trabalho3.h"
#include <stdlib.h>
#define VALOR 55
void pintaimagem();

int contaVeiculos(Imagem3C *img, Imagem3C *bg,
                  int contagem[N_TIPOS_DE_VEICULOS]) {
  for (int i = 0; i < N_TIPOS_DE_VEICULOS; i++) {
    contagem[i] = 0;
  }
  int i, j;
  int diferenca;
  int tamanho = 0;
  int tam_ultVei;
  int ehVeiculo = 0;
  // Cria imagem preto e branco;
  for (i = 0; i < img->altura; i++) {
    for (j = 0; j < img->largura; j++) {
      diferenca =
          (img->dados[0][i][j] + img->dados[1][i][j] + img->dados[2][i][j]) / 3;
      if (diferenca < VALOR) {
        img->dados[0][i][j] = 255;
        img->dados[1][i][j] = 255;
        img->dados[2][i][j] = 255;
      } else {
        img->dados[0][i][j] = 0;
        img->dados[1][i][j] = 0;
        img->dados[2][i][j] = 0;
      }
    }
  }
  for (i = 0; i < img->altura; i++) {
    for (j = 0; j < img->largura; j++) {
      ehVeiculo = 0;
      if (img->dados[0][i][j] == 255 && img->dados[1][i][j] == 255 &&
          img->dados[2][i][j] == 255) {
        tamanho++;
      }
      if (tamanho > 50) {
        ehVeiculo = 1;
      }
    }
  }

  salvaImagem3C(img, "TesteCores.mbp");
  return 0;
}
