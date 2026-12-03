#include "imagem.h"
#include "trabalho3.h"
#include <stdlib.h>
// Limite para decidir qual pixel vai se tornar 1 e qual vai se tornar 0
#define LIMIAR_COMP 30

void preencheMat(int **mat, int li, int co, int altura, int largura,
                 int indice) {
  mat[li][co] = indice;
  int noRot = 0;
  while (!noRot)
    for (int i = 0; i < altura; i++)
      for (int j = 0; j < largura; j++) {
        if (mat[i][j] == indice) {
          mat[i + 1][j] = indice;
          mat[i - 1][j] = indice;
          mat[i][j + 1] = indice;
          mat[i][j - 1] = indice;
          mat[i + 1][j + 1] = indice;
          mat[i - 1][j + 1] = indice;
          mat[i + 1][j - 1] = indice;
          mat[i - 1][j - 1] = indice;
        } else
          noRot = 1;
      }
}

int contaVeiculos(Imagem3C *img, Imagem3C *bg,
                  int contagem[N_TIPOS_DE_VEICULOS]) {
  int i, j, diff; // além dos contadores, essa diff é a var que vai guardar a
                  // diferênca entre pixeis
  int altura = img->altura;
  int largura = img->largura;
  // Zerando o contador, para ter certeza que não está sendo enviado lixo para a
  // main
  for (i = 0; i < N_TIPOS_DE_VEICULOS; i++) {
    contagem[i] = 0;
  }
  // Alocação da matriz de máscara binária
  int **mask_bin = malloc(altura * sizeof(int *));
  for (i = 0; i < altura; i++) {
    mask_bin[i] = malloc(largura * sizeof(int));
  }
  // Aqui o programa percorre cada pixel e compara a img com bg, e guarda cada
  // canal em uma var separada (R G e B)
  for (i = 0; i < altura; i++) {
    for (j = 0; j < largura; j++) {
      int dR = abs(img->dados[0][i][j] - bg->dados[0][i][j]),
          dG = abs(img->dados[1][i][j] - bg->dados[1][i][j]),
          dB = abs(img->dados[2][i][j] - bg->dados[2][i][j]);
      // Estrutura para encontrar qual é a maior diferênca entre os canais,
      // resultando em um resultado mais consistênte
      diff = dR;
      if (dG > diff)
        diff = dG;
      if (dB > diff)
        diff = dB;
      // Traduz a imagem para binário
      if (diff > LIMIAR_COMP)
        mask_bin[i][j] = 1;
      else
        mask_bin[i][j] = 0;
    }
  }
  // Função auxiliar para não perder a matriz original na hora de fazer a
  // comparação entre vizinhos
  int **aux = malloc(altura * sizeof(int *));
  for (i = 0; i < altura; i++) {
    aux[i] = malloc(largura * sizeof(int));
    for (j = 0; j < largura; j++) {
      aux[i][j] = mask_bin[i][j];
    }
  }
  // Compara os vizinhos do pixel atual, se eles forem em maioria brancos, o
  // pixel atual copia esse estado
  for (i = 1; i < altura - 1; i++) {
    for (j = 1; j < largura - 1; j++) {
      int soma = mask_bin[i + 1][j] + mask_bin[i - 1][j] + mask_bin[i][j + 1] +
                 mask_bin[i][j - 1] + mask_bin[i + 1][j + 1] +
                 mask_bin[i - 1][j + 1] + mask_bin[i + 1][j - 1] +
                 mask_bin[i - 1][j - 1];
      if (soma >= 4)
        aux[i][j] = 1;
      else
        aux[i][j] = 0;
    }
  }
  // Copia a aux que está com os pixeis corrigidos para a mascara binária
  // original
  for (i = 0; i < altura; i++) {
    for (j = 0; j < largura; j++) {
      mask_bin[i][j] = aux[i][j];
    }
    free(aux[i]);
  }
  free(aux);
  for (int i = 0; i < altura; i++)
    for (int j = 0; j < largura; j++) {
      if (mask_bin[i][j] == 1)
        preencheMat(mask_bin, i, j, altura, largura, 2);
    }
  // Apenas para testes visuais. não interfere na função e será removido quando
  // terminarmos a função.
  Imagem1C *imagemTeste = criaImagem1C(largura, altura);
  for (i = 0; i < altura; i++) {
    for (j = 0; j < largura; j++) {
      if (mask_bin[i][j] == 1)
        imagemTeste->dados[i][j] = 255;
      else if (mask_bin[i][j] == 0)
        imagemTeste->dados[i][j] = 0;
      else
        mask_bin[i][j] = 100;
    }
  }
  salvaImagem1C(imagemTeste, "TesteMascaraBinaria.bmp");
  destroiImagem1C(imagemTeste);
  return 0;
}
