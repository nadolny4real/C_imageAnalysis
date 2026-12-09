# Contador de veículos por subtração de fundo

Projeto desenvolvido em equipe para o terceiro trabalho da disciplina **ICSF13 — Fundamentos de Programação 1**, do primeiro período da UTFPR — Campus Curitiba (2026/2).

O objetivo do trabalho é implementar a função `contaVeiculos()`, que recebe uma imagem contendo veículos e a imagem correspondente do cenário de fundo (*background*). A partir da comparação entre as duas imagens, o programa deve identificar os veículos presentes, contá-los e classificá-los de acordo com o tamanho.

<p align="center">
  <img width="35%" alt="Exemplo de imagem de entrada com veículos" src="https://github.com/user-attachments/assets/a9187250-10d0-422f-b275-4ebb33aef815" />
</p>
<p align="center"><em>Exemplo de imagem de entrada.</em></p>

> **Estado da implementação:** a versão atual contém a segmentação da imagem, a limpeza da máscara binária e a rotulagem dos componentes conectados. A classificação por tamanho e a atualização das contagens ainda não foram concluídas. Essa distinção é detalhada na seção [Estado atual](#estado-atual).

## Visão geral

A solução foi dividida em etapas:

```mermaid
flowchart TD
    A[Imagem de entrada + background] --> B[Comparação dos pixels]
    B --> C[Máscara binária]
    C --> D[Limpeza da máscara]
    D --> E[Rotulagem dos componentes]
    E --> F[Cálculo da área de cada componente]
    F --> G[Classificação por tamanho]
    G --> H[Contagem por categoria]
```

---

## Como funciona

### 1. Máscara binária

Comparamos a imagem recebida com o fundo, pixel a pixel, para separar o que se manteve (fundo) do que mudou (objeto/veículo). O resultado é uma **máscara binária**: `1` para pixel que mudou e `0` para fundo.

<p align="center">
  <img width="60%" alt="Comparação entre a imagem original e o fundo separado" src="https://github.com/user-attachments/assets/6176236a-ccaf-4649-b225-5a301fc493b1" />
</p>

Testamos duas formas de decidir se um pixel mudou:

| Abordagem | Critério | Resultado |
|---|---|---|
| Média das diferenças | média da diferença dos canais R, G e B | Muito ruído e lacunas dentro dos veículos |
| **Maior diferença (adotada)** | maior diferença entre os canais R, G e B > `LIMIAR_DIFERENCA` | Bem menos ruído e máscara consistente |

**Por que a média falha:** se o veículo tem uma cor em que dois canais são parecidos com os do fundo e apenas um muda, a média "dilui" essa mudança e o pixel é tratado como fundo, mesmo sendo parte de um veículo. Com a maior diferença, basta um único canal mudar o suficiente.

[Exemplo de imagem com a média da diferença]

<p align="center">
  <img width="45%" alt="Máscara binária obtida com a maior diferença entre canais" src="https://github.com/user-attachments/assets/df685635-33d6-4907-a2c0-b38a4714a3eb" />
  <img width="35%" alt="Resultado da máscara com a maior diferença entre canais" src="https://github.com/user-attachments/assets/fc9af849-b519-4a15-a14f-4344794e7d97" />
</p>
<p align="center"><em>Máscara obtida com a maior diferença entre canais.</em></p>

### 2. Limpeza da máscara

Mesmo assim, sobram pixels errados na máscara. Para corrigir, percorremos a imagem decidindo cada pixel com base nos seus 8 vizinhos: um pixel fica branco (`1`) se **pelo menos `MIN_VIZINHOS_BRANCOS` (4) vizinhos forem brancos**; caso contrário, vira preto (`0`).

Detalhes da implementação:

- A leitura é feita na máscara original e a escrita em uma cópia, para que o resultado não dependa da ordem da varredura.
- Os pixels da borda não são alterados, pois não possuem os 8 vizinhos dentro da imagem.

<p align="center">
  <img width="55%" alt="Exemplo da contagem de vizinhos na limpeza da máscara" src="https://github.com/user-attachments/assets/cbee8bb7-dd58-49f9-9999-fcd254706382" />
</p>

[Exemplo da máscara binária já limpa]

### 3. Rotulagem dos objetos

Com a máscara limpa, é preciso identificar cada objeto individualmente. Para isso:

- `procuraOBJ()` percorre a máscara até encontrar um pixel `1` que ainda não tenha rótulo.
- Quando encontra, chama `rotulaOBJ()`, que percorre **todo o objeto conectado** a partir desse pixel (a *semente*), rotula cada pixel com o id do objeto e **devolve a área** encontrada.

A semente e os demais pixels são guardados na pilha como um único número, obtido por **achatamento da matriz**:

```c
indice = linha * largura + coluna;   // para empilhar
linha  = indice / largura;           // para recuperar
coluna = indice % largura;
```

<p align="center">
  <img width="35%" alt="Achatamento da matriz em um vetor" src="https://github.com/user-attachments/assets/53a3551d-2ed5-423b-9a0b-e15297874eaf" />
</p>

A pilha funciona como uma pilha de pratos: o último pixel colocado é o primeiro a sair.

1. A semente é marcada na matriz de rótulos e colocada na pilha.
2. Enquanto a pilha não estiver vazia, o pixel do topo é retirado, a área é incrementada e seus 8 vizinhos são examinados.
3. Todo vizinho que seja `1` na máscara e ainda `0` na matriz de rótulos é rotulado e colocado na pilha.
4. Quando a pilha esvazia, o objeto inteiro foi percorrido e a área é devolvida.

Como o pixel é rotulado no momento em que entra na pilha, nenhum pixel é empilhado duas vezes. Por isso uma pilha de tamanho `altura × largura`, alocada uma única vez em `contaVeiculos()` e reaproveitada entre os objetos, é sempre suficiente.

<p align="center">
  <img width="45%" alt="Funcionamento da pilha na rotulagem de um objeto" src="https://github.com/user-attachments/assets/beaf8281-8a50-43c1-86fb-b76858cff7d1" />
</p>

### 4. Classificação por tamanho

> **Em desenvolvimento:** esta etapa ainda não foi implementada (veja [Estado atual](#estado-atual)). Abaixo está o comportamento planejado.

A área devolvida por `rotulaOBJ()` é usada para classificar o veículo de acordo com seu tamanho estimado. Objetos com área menor que `AREA_MINIMA` são descartados, pois são considerados ruído.

[Tabela com as faixas de área de cada tipo de veículo]

[Exemplo do resultado da classificação]

---

## Documentação do código

### Constantes

| Constante | Valor | Descrição |
|---|---|---|
| `LIMIAR_DIFERENCA` | 30 | Diferença mínima entre um pixel da imagem e o mesmo pixel do fundo para que seja considerado parte de um veículo. |
| `MIN_VIZINHOS_BRANCOS` | 4 | Quantidade mínima de vizinhos brancos (entre os 8 ao redor) para que um pixel permaneça branco após a limpeza da máscara. |
| `AREA_MINIMA` | 30 | Área mínima para que um objeto seja contabilizado. Evita contar ruído como veículo. |

### Funções

| Função | Descrição |
|---|---|
| `int contaVeiculos(Imagem3C* img, Imagem3C* bg, int contagem[N_TIPOS_DE_VEICULOS])` | **Função principal.** Executa todo o processamento e preenche o vetor `contagem` com a quantidade de veículos de cada tipo. [Descrever o valor de retorno conforme o enunciado] |
| `void zeraContagem(int contagem[N_TIPOS_DE_VEICULOS])` | Zera o vetor de contagem, garantindo que ele não contenha lixo de memória. |
| `int** alocaMatrizInt(int altura, int largura)` | Função auxiliar que aloca uma matriz de inteiros. |
| `void liberaMatrizInt(int** matriz, int altura)` | Libera (`free`) uma matriz alocada por `alocaMatrizInt()`. |
| `int** criaMascaraBinaria(Imagem3C* img, Imagem3C* bg, int altura, int largura)` | Cria a máscara binária comparando a imagem com o fundo (maior diferença entre canais). |
| `void limpaMascara(int** mascara, int altura, int largura)` | Remove grande parte do ruído da máscara usando a contagem de vizinhos brancos. |
| `int rotulaOBJ(int** mascara, int** rotulos, int altura, int largura, int linhaInicial, int colunaInicial, int id, int* pilha)` | Percorre um objeto a partir da semente, rotula seus pixels na matriz de rótulos e devolve sua área. |
| `void procuraOBJ(int** mascara, int** rotulos, int altura, int largura, int* pilha, int* contagem)` | Percorre a máscara procurando pixels `1` ainda sem rótulo e chama `rotulaOBJ()` para cada novo objeto. |
| `void salvaMascaraDebug(int** mascara, int altura, int largura, char* nomeArquivo)` | Salva a máscara como imagem (preto = fundo, branco = objeto). Usada apenas na depuração, para conferir se os resultados estão consistentes. |

---

## Como compilar e executar

[Comandos de compilação e execução do projeto]

---

## Limitações conhecidas

- Veículos que se tocam na imagem formam um único objeto conectado e são contados como um só.
- `LIMIAR_DIFERENCA`, `MIN_VIZINHOS_BRANCOS` e `AREA_MINIMA` são valores fixos; mudanças fortes de iluminação entre o fundo e a imagem podem gerar falsos positivos.
- A limpeza da máscara não altera os pixels da borda da imagem.

---

## Equipe

- João Vitor Nadolny
- Lucas
- Sophia
