#include "trabalho3.h"
#include <stdlib.h>
#define LIMIAR_COMP 30
int contaVeiculos(Imagem3C *img, Imagem3C *bg,int contagem[N_TIPOS_DE_VEICULOS]) {
  int i, j, diff;
  for (i = 0; i < N_TIPOS_DE_VEICULOS; i++) {
    contagem[i] = 0;
  }
  int **mask_bin = malloc(img->altura * sizeof(int));
  for (i = 0; i < img->altura; i++){
    mask_bin[i] = malloc(img->largura * sizeof(int));
  }
  for(i = 0; i < img->altura; i++){
    for(j = 0; j < img->largura; j++){
      diff = (abs(img->dados[0][i][j] - bg->dados[0][i][j]) + abs(img->dados[0][i][j] - bg->dados[0][i][j]) + abs(img->dados[0][i][j] - bg->dados[0][i][j]))/3;
      if (diff > LIMIAR_COMP)
        mask_bin[i][j] = 1;
      else
         mask_bin[i][j] = 0;

    }
  }


  return 0;
}
