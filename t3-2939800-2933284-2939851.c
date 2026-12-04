/*============================================================================*/
/* ICSF13 - 2026-2 - TRABALHO 3                                               */
/*----------------------------------------------------------------------------*/
/* Contagem e classificacao de veiculos em imagens com fundo conhecido.       */
/*============================================================================*/

#include <stdlib.h>

#include "imagem.h"
#include "trabalho3.h"

/*============================================================================*/

/* Diferenca minima entre um pixel da imagem e o mesmo pixel do fundo para que
 * ele seja considerado parte de um veiculo. */
#define LIMIAR_DIFERENCA 30

/* Quantidade minima de vizinhos brancos (entre os 8 ao redor) para que um
 * pixel permaneca branco depois da limpeza da mascara. */
#define MIN_VIZINHOS_BRANCOS 4

/*============================================================================*/

int contaVeiculos (Imagem3C* img, Imagem3C* bg,
                   int contagem [N_TIPOS_DE_VEICULOS])
{
  int altura = (int) img->altura;
  int largura = (int) img->largura;
  int linha, coluna;

  /*------------------------------------------------------------------*/
  /* Zerar a contagem: o main nao inicializa o vetor e compara os      */
  /* valores depois, entao todas as posicoes precisam estar definidas. */
  /*------------------------------------------------------------------*/
  for (int tipo = 0; tipo < N_TIPOS_DE_VEICULOS; tipo++)
    contagem [tipo] = 0;

  /*------------------------------------------------------------------*/
  /* Mascara binaria: 1 = pixel diferente do fundo, 0 = fundo.         */
  /*------------------------------------------------------------------*/
  int** mascara = malloc (altura * sizeof (int*));
  for (linha = 0; linha < altura; linha++)
    mascara [linha] = malloc (largura * sizeof (int));

  for (linha = 0; linha < altura; linha++)
  {
    for (coluna = 0; coluna < largura; coluna++)
    {
      /* Diferenca absoluta de cada canal entre a imagem e o fundo. */
      int difR = abs (img->dados [0][linha][coluna] -
                      bg->dados [0][linha][coluna]);
      int difG = abs (img->dados [1][linha][coluna] -
                      bg->dados [1][linha][coluna]);
      int difB = abs (img->dados [2][linha][coluna] -
                      bg->dados [2][linha][coluna]);

      /* Usar a maior diferenca entre os canais evita perder mudancas que
       * acontecem em apenas um deles. */
      int maiorDiferenca = difR;
      if (difG > maiorDiferenca)
        maiorDiferenca = difG;
      if (difB > maiorDiferenca)
        maiorDiferenca = difB;

      if (maiorDiferenca > LIMIAR_DIFERENCA)
        mascara [linha][coluna] = 1;
      else
        mascara [linha][coluna] = 0;
    }
  }

  /*------------------------------------------------------------------*/
  /* Limpeza: um pixel fica branco se pelo menos MIN_VIZINHOS_BRANCOS  */
  /* dos 8 vizinhos forem brancos. A leitura e feita na mascara e a    */
  /* escrita em uma copia, para nao depender da ordem da varredura.    */
  /*------------------------------------------------------------------*/
  int** mascaraAuxiliar = malloc (altura * sizeof (int*));
  for (linha = 0; linha < altura; linha++)
  {
    mascaraAuxiliar [linha] = malloc (largura * sizeof (int));
    for (coluna = 0; coluna < largura; coluna++)
      mascaraAuxiliar [linha][coluna] = mascara [linha][coluna];
  }

  /* A borda nao e alterada porque nao possui os 8 vizinhos dentro da imagem. */
  for (linha = 1; linha < altura - 1; linha++)
  {
    for (coluna = 1; coluna < largura - 1; coluna++)
    {
      int vizinhosBrancos =
          mascara [linha - 1][coluna - 1] + mascara [linha - 1][coluna] +
          mascara [linha - 1][coluna + 1] + mascara [linha][coluna - 1] +
          mascara [linha][coluna + 1] + mascara [linha + 1][coluna - 1] +
          mascara [linha + 1][coluna] + mascara [linha + 1][coluna + 1];

      if (vizinhosBrancos >= MIN_VIZINHOS_BRANCOS)
        mascaraAuxiliar [linha][coluna] = 1;
      else
        mascaraAuxiliar [linha][coluna] = 0;
    }
  }

  /* Copia o resultado da limpeza de volta para a mascara. */
  for (linha = 0; linha < altura; linha++)
  {
    for (coluna = 0; coluna < largura; coluna++)
      mascara [linha][coluna] = mascaraAuxiliar [linha][coluna];

    free (mascaraAuxiliar [linha]);
  }
  free (mascaraAuxiliar);

  /*------------------------------------------------------------------*/
  /* Proximo passo: rotulagem dos componentes conexos (cada veiculo    */
  /* recebe um numero distinto) e classificacao por area.               */
  /*------------------------------------------------------------------*/

  /*------------------------------------------------------------------*/
  /* Visualizacao temporaria: 0 vira preto e 1 vira branco.            */
  /* Serve apenas para depuracao e deve ser removida no final.         */
  /*------------------------------------------------------------------*/
  Imagem1C* imagemDebug = criaImagem1C (largura, altura);
  for (linha = 0; linha < altura; linha++)
    for (coluna = 0; coluna < largura; coluna++)
      imagemDebug->dados [linha][coluna] =
          (mascara [linha][coluna] != 0) ? 255 : 0;

  salvaImagem1C (imagemDebug, "TesteMascaraBinaria.bmp");
  destroiImagem1C (imagemDebug);

  /* Libera a mascara alocada no inicio da funcao. */
  for (linha = 0; linha < altura; linha++)
    free (mascara [linha]);
  free (mascara);

  return 0;
}
