/* ICSF13 - 2026-2 - TRABALHO 3                                               */
/*João Vitor Nadolny, 2939800 - Lucas Costa de Souza, 2933284 - Sophia Bogeski
 * Golpian, 2939851*/
#include "trabalho3.h"
#include <stdlib.h>

/* Diferenca minima entre um pixel da imagem e o mesmo pixel do fundo para que
 * ele seja considerado parte de um veiculo. */
#define LIMIAR_DIFERENCA 30

/* Quantidade minima de vizinhos brancos (entre os 8 ao redor) para que um
 * pixel vire branco na limpeza da mascara. Pixels com menos vizinhos ficam
 * pretos, o que tambem remove pixels brancos isolados. */
#define MIN_VIZINHOS_BRANCOS 4

/*Feito para impedir que contabilizemos ruido na hora de receber um objeto*/
#define AREA_MINIMA 300

/* Dimensoes minimas da bounding box para considerar um componente como veiculo.
 * Evita falsos positivos de ruido fino/comprido que passam no filtro de area.
 * Motos reais observadas: ~60x26. */
#define LARGURA_MINIMA_CAIXA 15
#define ALTURA_MINIMA_CAIXA 15

// Garante que a contagem de veiculos vai chegar zerada, para termos certeza que
// nao vamos retornar lixo.
void zeraContagem(int contagem[N_TIPOS_DE_VEICULOS]) {
  for (int tipo = 0; tipo < N_TIPOS_DE_VEICULOS; tipo++)
    contagem[tipo] = 0;
}

// Realiza o alocamento dinamico da matriz
int **alocaMatrizInt(int altura, int largura) {
  int **matriz = malloc((size_t)altura * sizeof(int *));
  if (matriz == NULL)
    return NULL;

  for (int linha = 0; linha < altura; linha++) {
    matriz[linha] = malloc((size_t)largura * sizeof(int));
    if (matriz[linha] == NULL) {
      for (int anterior = 0; anterior < linha; anterior++)
        free(matriz[anterior]);
      free(matriz);
      return NULL;
    }
  }

  return matriz;
}

// Realiza a liberação da matriz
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

// Rotula todos os pixels conectados a partir de (linhaInicial, colunaInicial)
// usando busca em profundidade (DFS) Também calcula a área do objeto e os
// limites do retângulo (min/max)
int rotulaOBJ(int **mascara, int **rotulos, int altura, int largura,
              int linhaInicial, int colunaInicial, int id, int *pilha,
              int *minL, int *maxL, int *minC, int *maxC) {
  int topo = 0, area = 0;

  // Inicia os limites do objeto no pixel de partida
  *minL = linhaInicial;
  *maxL = linhaInicial;
  *minC = colunaInicial;
  *maxC = colunaInicial;

  // Marca o pixel inicial e empilha sua posição linearizada
  rotulos[linhaInicial][colunaInicial] = id;
  pilha[topo] = linhaInicial * largura + colunaInicial;
  topo++;

  while (topo > 0) {
    // Desempilha o próximo pixel e converte o índice 1D de volta para (linha,
    // coluna)
    topo--;
    int indice = pilha[topo];
    int linha = indice / largura;
    int coluna = indice % largura;

    area++;

    // Atualiza os limites caso o pixel atual expanda as bordas do objeto
    if (linha < *minL)
      *minL = linha;
    if (linha > *maxL)
      *maxL = linha;
    if (coluna < *minC)
      *minC = coluna;
    if (coluna > *maxC)
      *maxC = coluna;

    // Percorre os 8 vizinhos ao redor do pixel atual
    for (int dl = -1; dl <= 1; dl++)
      for (int dc = -1; dc <= 1; dc++) {
        if (dl == 0 && dc == 0)
          continue;

        int nl = linha + dl;
        int nc = coluna + dc;

        // Ignora se sair dos limites da matriz
        if (nl < 0 || nl >= altura || nc < 0 || nc >= largura)
          continue;
        // Ignora se o vizinho não fizer parte do objeto
        if (mascara[nl][nc] != 1)
          continue;
        // Ignora se o vizinho já tiver sido rotulado
        if (rotulos[nl][nc] != 0)
          continue;

        // Marca o vizinho e empilha para visitar depois
        rotulos[nl][nc] = id;
        pilha[topo] = nl * largura + nc;
        topo++;
      }
  }

  return area;
}

void classificaVeiculo(int *contagem, int area, int larguraCaixa) {
  /* Classificacao por area + largura da bbox.
   * Alguns LONGO2 ficam "esburacados" na mascara (cor parecida com a estrada),
   * entao a AREA cai e pode parecer LONGO. A bbox mantem o tamanho externo:
   * LONGO ~278-280 px, LONGO2 ~355-358 px. */
  /* Componentes com area entre 300 e 799 nao entram em nenhuma faixa e sao
   * descartados como ruido. */
  if (area >= 800 && area < 1500) {
    contagem[0]++; // moto
  } else if (area >= 1500 && area < 8000) {
    contagem[1]++; // medio
  } else if (area >= 20000 || larguraCaixa >= 320) {
    contagem[3]++; // longo2 (area normal ou bbox larga)
  } else if (area >= 8000) {
    contagem[2]++; // longo
  }
}

// Passa pela imagem inteira procurando objetos novos, descarta ruido por area
// e por forma da bounding box, e manda os validos para a classificacao.
void procuraOBJ(int **mascara, int **rotulos, int altura, int largura,
                int *pilha, int *contagem) {

  int idComponentes = 0; // Conta quantos objetos diferentes já achamos
  for (int i = 0; i < altura; i++)
    for (int j = 0; j < largura; j++)
      if (mascara[i][j] == 1 && rotulos[i][j] == 0) {
        idComponentes++;

        /* Bbox do componente (preenchida por rotulaOBJ). */
        int minL = 0, maxL = 0, minC = 0, maxC = 0;

        int area = rotulaOBJ(mascara, rotulos, altura, largura, i, j,
                             idComponentes, pilha, &minL, &maxL, &minC, &maxC);

        // Filtra ruídos pela área total antes de calcular as dimensões da caixa
        if (area >= AREA_MINIMA) {
          int larguraCaixa = (maxC - minC + 1);
          int alturaCaixa = (maxL - minL + 1);
          // Exige largura e altura mínimas para considerar como veículo válido
          if (larguraCaixa >= LARGURA_MINIMA_CAIXA &&
              alturaCaixa >= ALTURA_MINIMA_CAIXA)
            classificaVeiculo(contagem, area, larguraCaixa);
        }
      }
}

// Gera a máscara do quadro, identifica/classifica objetos, libera memória e
// retorna o total.
int contaVeiculos(Imagem3C *img, Imagem3C *bg,
                  int contagem[N_TIPOS_DE_VEICULOS]) {
  int altura = (int)img->altura;
  int largura = (int)img->largura;

  zeraContagem(contagem);

  // Cria e limpa a máscara binária comparando imagem atual com o fundo
  int **mascara = criaMascaraBinaria(img, bg, altura, largura);
  limpaMascara(mascara, altura, largura);

  // Inicializa matriz de rótulos com 0 para indicar pixels ainda não visitados
  int **rotulos = alocaMatrizInt(altura, largura);
  for (int i = 0; i < altura; i++)
    for (int j = 0; j < largura; j++)
      rotulos[i][j] = 0;

  // Aloca pilha com capacidade para todos os pixels
  int *pilha = malloc(altura * largura * sizeof(int));

  procuraOBJ(mascara, rotulos, altura, largura, pilha, contagem);

  liberaMatrizInt(mascara, altura);

  liberaMatrizInt(rotulos, altura);

  free(pilha);
  return contagem[0] + contagem[1] + contagem[2] + contagem[3];
}
