#include "imagem.h"
#include "trabalho3.h"
#include <stdlib.h>
#define LIMIAR_COMP 30
int contaVeiculos(Imagem3C *img, Imagem3C *bg,int contagem[N_TIPOS_DE_VEICULOS]) {
  int i, j, diff;
  for (i = 0; i < N_TIPOS_DE_VEICULOS; i++) {
    contagem[i] = 0;
  }
  int **mask_bin = malloc(img->altura * sizeof(int*));
  for (i = 0; i < img->altura; i++){
    mask_bin[i] = malloc(img->largura * sizeof(int));
  }
  for(i = 0; i < img->altura; i++){
    for(j = 0; j < img->largura; j++){
      int dR = abs(img->dados[0][i][j] - bg->dados[0][i][j]) , dG = abs(img->dados[1][i][j] - bg->dados[1][i][j]) , dB = abs(img->dados[2][i][j] - bg->dados[2][i][j]);
      diff = dR;
      if(dG > diff) diff = dG;
      if (dB > diff) diff = dB;
      if (diff > LIMIAR_COMP)
        mask_bin[i][j] = 1;
      else
         mask_bin[i][j] = 0;

    }
  }
  int **aux = malloc(img->altura * sizeof(int*));
  for (i = 0; i < img->altura; i++){
    aux[i] = malloc(img->largura * sizeof(int));
    for (j = 0; j < img->largura; j++){
      aux[i][j] = mask_bin[i][j];
    }
  }
  for (i = 1; i < img->altura - 1; i++){
    for(j = 1; j < img->largura - 1; j++){
      int soma = mask_bin[i+1][j] + mask_bin[i-1][j] + mask_bin[i][j + 1] + mask_bin[i][j-1] + mask_bin[i+1][j+1] + mask_bin[i-1][j+1] + mask_bin[i+1][j-1] + mask_bin[i-1][j-1];
      if (soma >= 4)
        aux[i][j] = 1;
      else
        aux[i][j] = 0;
    }
  }
  for (i = 0; i < img->altura; i++){
    for (j = 0; j < img->largura; j++){
      mask_bin[i][j] = aux[i][j];
    }
    free(aux[i]);
  }
  free(aux);



  Imagem1C* imagemTeste = criaImagem1C(img->largura, img->altura);
  for (i = 0; i < img->altura; i++){
    for (j = 0; j < img->largura; j++){
      if(mask_bin[i][j] == 1) imagemTeste->dados[i][j] = 255;
      else imagemTeste->dados[i][j] = 0;
    }
  }
  salvaImagem1C(imagemTeste, "TesteMascaraBinaria.bmp");
  destroiImagem1C(imagemTeste);
  return 0;
}
