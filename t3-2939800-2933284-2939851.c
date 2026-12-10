/* ICSF13 - 2026-2 - TRABALHO 3                                               */

#include "trabalho3.h"
#include <stdlib.h>

// REMOVER
#include <stdio.h>

/* Diferenca minima entre um pixel da imagem e o mesmo pixel do fundo para que
 * ele seja considerado parte de um veiculo. */
#define LIMIAR_DIFERENCA 30

/* Quantidade minima de vizinhos brancos (entre os 8 ao redor) para que um
 * pixel permaneca branco depois da limpeza da mascara. */
#define MIN_VIZINHOS_BRANCOS 4

/*Feito para impedir que contabilizemos ruido na hora de receber um objeto*/
#define AREA_MINIMA 300

// Garante que a contagem de veiculos vai chegar zerada, para termos certeza que
// nao vamos retornar lixo.
void zeraContagem(int contagem[N_TIPOS_DE_VEICULOS]) {
  for (int tipo = 0; tipo < N_TIPOS_DE_VEICULOS; tipo++)
    contagem[tipo] = 0;
}

int **alocaMatrizInt(int altura, int largura) {
  int **matriz = malloc(altura * sizeof(int *));

  for (int linha = 0; linha < altura; linha++)
    matriz[linha] = malloc(largura * sizeof(int));

  return matriz;
}

void liberaMatrizInt(int **matriz, int altura) {
  for (int linha = 0; linha < altura; linha++)
    free(matriz[linha]);

  free(matriz);
}

int **criaMascaraBinaria(Imagem3C *img, Imagem3C *bg, int altura, int largura) {
  /* Mascara binaria: 1 = pixel diferente do fundo, 0 = fundo. */
  int **mascara = alocaMatrizInt(altura, largura);

  for (int linha = 0; linha < altura; linha++) {
    for (int coluna = 0; coluna < largura; coluna++) {
      /* Diferenca absoluta de cada canal entre a imagem e o fundo. */
      int difR =
          abs(img->dados[0][linha][coluna] - bg->dados[0][linha][coluna]);
      int difG =
          abs(img->dados[1][linha][coluna] - bg->dados[1][linha][coluna]);
      int difB =
          abs(img->dados[2][linha][coluna] - bg->dados[2][linha][coluna]);

      /* Usar a maior diferenca entre os canais evita perder mudancas que
       * acontecem em apenas um deles. */
      int maiorDiferenca = difR;
      if (difG > maiorDiferenca)
        maiorDiferenca = difG;
      if (difB > maiorDiferenca)
        maiorDiferenca = difB;

      if (maiorDiferenca > LIMIAR_DIFERENCA)
        mascara[linha][coluna] = 1;
      else
        mascara[linha][coluna] = 0;
    }
  }

  return mascara;
}

void limpaMascara(int **mascara, int altura, int largura) {
  /* Um pixel fica branco se pelo menos MIN_VIZINHOS_BRANCOS dos 8 vizinhos
   * forem brancos. A leitura e feita na mascara e a escrita em uma copia,
   * para nao depender da ordem da varredura. */
  int **mascaraAuxiliar = alocaMatrizInt(altura, largura);

  for (int linha = 0; linha < altura; linha++)
    for (int coluna = 0; coluna < largura; coluna++)
      mascaraAuxiliar[linha][coluna] = mascara[linha][coluna];

  /* A borda nao e alterada porque nao possui os 8 vizinhos dentro da imagem. */
  for (int linha = 1; linha < altura - 1; linha++) {
    for (int coluna = 1; coluna < largura - 1; coluna++) {
      int vizinhosBrancos =
          mascara[linha - 1][coluna - 1] + mascara[linha - 1][coluna] +
          mascara[linha - 1][coluna + 1] + mascara[linha][coluna - 1] +
          mascara[linha][coluna + 1] + mascara[linha + 1][coluna - 1] +
          mascara[linha + 1][coluna] + mascara[linha + 1][coluna + 1];

      if (vizinhosBrancos >= MIN_VIZINHOS_BRANCOS)
        mascaraAuxiliar[linha][coluna] = 1;
      else
        mascaraAuxiliar[linha][coluna] = 0;
    }
  }

  /* Copia o resultado da limpeza de volta para a mascara. */
  for (int linha = 0; linha < altura; linha++)
    for (int coluna = 0; coluna < largura; coluna++)
      mascara[linha][coluna] = mascaraAuxiliar[linha][coluna];

  liberaMatrizInt(mascaraAuxiliar, altura);
}

int rotulaOBJ(int **mascara, int **rotulos, int altura, int largura,
              int linhaInicial, int colunaInicial, int id, int *pilha,
              int *minL, int *maxL, int *minC, int *maxC) {
  int topo = 0, area = 0;

  *minL = linhaInicial;
  *maxL = linhaInicial;
  *minC = colunaInicial;
  *maxC = colunaInicial;

  rotulos[linhaInicial][colunaInicial] = id;
  pilha[topo] = linhaInicial * largura + colunaInicial;
  topo++;
  while (topo > 0) {
    topo--;
    int indice = pilha[topo];
    int linha = indice / largura;
    int coluna = indice % largura;
    area++;
    if (linha < *minL) *minL = linha;
    if (linha > *maxL) *maxL = linha;
    if (coluna < *minC) *minC = coluna;
    if (coluna > *maxC) *maxC = coluna;

      for (int dl = -1; dl <= 1; dl++)
      for (int dc = -1; dc <= 1; dc++) {
        if (dl == 0 && dc == 0)
          continue;
        int nl = linha + dl;
        int nc = coluna + dc;
        if (nl < 0 || nl >= altura || nc < 0 || nc >= largura)
          continue;
        if (mascara[nl][nc] != 1)
          continue;
        if (rotulos[nl][nc] != 0)
          continue;
        rotulos[nl][nc] = id;
        pilha[topo] = nl * largura + nc;
        topo++;
      }
  }
  // if (area > 1000)
  // printf("area = %d \n", area);
  return area;
}

void salvaMascaraDebug(int **mascara, int altura, int largura,
                       char *nomeArquivo) {
  /* Visualizacao temporaria: 0 vira preto e 1 vira branco.
   * Serve apenas para depuracao e deve ser removida no final. */
  Imagem1C *imagemDebug = criaImagem1C(largura, altura);

  for (int linha = 0; linha < altura; linha++)
    for (int coluna = 0; coluna < largura; coluna++)
      imagemDebug->dados[linha][coluna] =
          (mascara[linha][coluna] != 0) ? 255 : 0;

  salvaImagem1C(imagemDebug, nomeArquivo);
  destroiImagem1C(imagemDebug);
}

void classificaVeiculo(int *contagem, int area, int larguraCaixa) {
  /* TODO (bbox): use larguraCaixa (maxC-minC+1) para ajudar na classificacao.
   *
   * Por que: alguns LONGO2 ficam com a mascara "esburacada" (cor parecida com
   * a estrada, diff < LIMIAR_DIFERENCA), entao a AREA cai e pode parecer LONGO.
   * Mas a bbox (tamanho externo) continua grande.
   *
   * Medidas observadas:
   * - LONGO  real: largura bbox ~278-280 px
   * - LONGO2 real: largura bbox ~355-358 px (mesmo quando a area cai para ~12k-19k)
   * - MEDIO:      largura bbox ~96-110 px
   *
   * Dica de regra segura:
   * - mantenha moto/medio por area;
   * - considere LONGO2 se area >= 20000 OU larguraCaixa >= 320;
   * - caso contrario, se area >= 8000, e LONGO.
   *
   * Implemente abaixo (por enquanto esta igual ao criterio antigo, so por area): */

if (area >= 800 && area < 1500) {
  contagem[0]++;                 // moto
} else if (area >= 1500 && area < 8000) {
  contagem[1]++;                 // medio
} else if (area >= 20000 || larguraCaixa >= 320) {
  contagem[3]++;                 // longo2
} else if (area >= 8000) {
  contagem[2]++;                 // longo
}
  /* (larguraCaixa recebido para voce usar na regra acima) */
  (void)larguraCaixa;
}

void procuraOBJ(int **mascara, int **rotulos, int altura, int largura,
                int *pilha, int *contagem) {

  int idComponentes = 0;
  for (int i = 0; i < altura; i++)
    for (int j = 0; j < largura; j++)
      if (mascara[i][j] == 1 && rotulos[i][j] == 0) {
        idComponentes++;

        /* TODO (bbox): declare as variaveis da bbox aqui (minL, maxL, minC, maxC)
         * e passe os enderecos (&minL, &maxL, &minC, &maxC) para rotulaOBJ.
         * Depois calcule larguraCaixa = (maxC - minC + 1) e passe para classificaVeiculo. */
        int minL = 0, maxL = 0, minC = 0, maxC = 0; /* valores iniciais temporarios */

        int area = rotulaOBJ(mascara, rotulos, altura, largura, i, j,
                             idComponentes, pilha, &minL, &maxL, &minC, &maxC);
        if (area >= AREA_MINIMA) {
          int larguraCaixa = (maxC - minC + 1);
          classificaVeiculo(contagem, area, larguraCaixa);
        }
      }
}

int contaVeiculos(Imagem3C *img, Imagem3C *bg,
                  int contagem[N_TIPOS_DE_VEICULOS]) {
  int altura = (int)img->altura;
  int largura = (int)img->largura;

  zeraContagem(contagem);

  int **mascara = criaMascaraBinaria(img, bg, altura, largura);

  limpaMascara(mascara, altura, largura);

  int **rotulos = alocaMatrizInt(altura, largura);
  for (int i = 0; i < altura; i++)
    for (int j = 0; j < largura; j++)
      rotulos[i][j] = 0;

  int *pilha = malloc(altura * largura * sizeof(int));

  procuraOBJ(mascara, rotulos, altura, largura, pilha, contagem);

  salvaMascaraDebug(mascara, altura, largura, "TesteMascaraBinaria.bmp");

  liberaMatrizInt(mascara, altura);

  liberaMatrizInt(rotulos, altura);

  free(pilha);
  return contagem[0] + contagem[1] + contagem[2] + contagem[3];
}
