# Contador de veículos por subtração de fundo

Projeto desenvolvido em equipe para o terceiro trabalho da disciplina **ICSF13 — Fundamentos de Programação 1**, do primeiro período da UTFPR — Campus Curitiba (2026/2).

O objetivo do trabalho é implementar a função `contaVeiculos()`, que recebe uma imagem contendo veículos e a imagem correspondente do cenário de fundo (*background*). A partir da comparação entre as duas imagens, o programa deve identificar os veículos presentes, contá-los e classificá-los de acordo com o tamanho.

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

## Como funciona

### 1. Comparação entre a imagem e o fundo

A primeira etapa compara cada pixel da imagem de entrada com o pixel correspondente no *background*. A intenção é identificar as regiões que mudaram e que podem corresponder a veículos.

<img width="35%" alt="Exemplo de imagem de entrada com veículos" src="https://github.com/user-attachments/assets/a9187250-10d0-422f-b275-4ebb33aef815" />

<img width="476" height="241" alt="Comparação entre a imagem e o background" src="https://github.com/user-attachments/assets/6176236a-ccaf-4649-b225-5a301fc493b1" />

Durante o desenvolvimento, foram testadas duas maneiras de calcular a diferença entre os canais RGB:

- **Média das diferenças:** calcula a média das diferenças absolutas dos canais vermelho, verde e azul. Essa abordagem gerou ruído e lacunas nas regiões dos veículos. Quando apenas um dos canais apresenta uma mudança significativa, a média pode reduzir o impacto dessa diferença.
- **Maior diferença entre os canais:** considera a maior diferença absoluta entre os três canais. Assim, uma alteração significativa em apenas um canal já pode ser suficiente para identificar o pixel como parte de um objeto.

A segunda abordagem foi escolhida por produzir uma máscara mais consistente nos testes realizados.

<p align="center">
  <img width="45%" alt="Resultado da segmentação utilizando a maior diferença entre canais" src="https://github.com/user-attachments/assets/df685635-33d6-4907-a2c0-b38a4714a3eb" />
  <img width="35%" alt="Exemplo da máscara gerada" src="https://github.com/user-attachments/assets/fc9af849-b519-4a15-a14f-4344794e7d97" />
</p>

O resultado dessa etapa é uma **máscara binária**, na qual:

- `0` representa um pixel considerado parte do fundo;
- `1` representa um pixel que apresentou diferença suficiente em relação ao fundo.

A comparação é feita pela maior diferença absoluta entre os canais. Se essa diferença for maior que `LIMIAR_DIFERENCA`, o pixel recebe o valor `1`; caso contrário, recebe `0`.

### 2. Limpeza da máscara binária

A segmentação pode produzir pixels isolados e pequenas falhas nas regiões dos objetos. Para reduzir esses problemas, a função `limpaMascara()` analisa os oito vizinhos de cada pixel.

Um pixel permanece branco (`1`) quando pelo menos `MIN_VIZINHOS_BRANCOS` dos seus oito vizinhos também são brancos. Caso contrário, ele se torna preto (`0`).

A implementação utiliza uma matriz auxiliar: as decisões são tomadas com base na máscara original e gravadas na cópia. Isso evita que as alterações feitas durante a varredura influenciem a análise dos pixels seguintes. Os pixels da borda não são alterados, pois não possuem os oito vizinhos dentro da imagem.

<img width="558" height="360" alt="Exemplo do processamento de limpeza da máscara" src="https://github.com/user-attachments/assets/cbee8bb7-dd58-49f9-9999-fcd254706382" />

### 3. Rotulagem dos objetos

Depois da limpeza, o próximo passo é identificar cada objeto como um componente separado. Para isso, são utilizadas as funções `procuraOBJ()` e `rotulaOBJ()`.

A função `procuraOBJ()` percorre a máscara em busca de um pixel branco (`1`) que ainda não tenha sido rotulado. Quando encontra um, inicia a identificação de um novo componente chamando `rotulaOBJ()`.

A função `rotulaOBJ()` recebe a coordenada desse pixel inicial — chamada de *semente* — e percorre os pixels conectados a ele. Todos os pixels encontrados recebem o mesmo identificador, e a função devolve a área do componente em quantidade de pixels.

Para controlar quais pixels ainda precisam ser visitados, a implementação utiliza uma **pilha**. Como uma pilha de pratos, o último elemento inserido é o primeiro a ser retirado.

Cada posição da imagem é armazenada na pilha como um único índice, por meio do achatamento da matriz:

```c
indice = linha * largura + coluna;  // transforma linha e coluna em índice
linha  = indice / largura;          // recupera a linha
coluna = indice % largura;          // recupera a coluna
```

<img width="351" height="84" alt="Representação do achatamento da matriz" src="https://github.com/user-attachments/assets/53a3551d-2ed5-423b-9a0b-e15297874eaf" />

O processo de rotulagem funciona da seguinte maneira:

1. A coordenada inicial é marcada na matriz de rótulos e colocada na pilha.
2. Enquanto a pilha não estiver vazia, o elemento do topo é retirado.
3. Os oito vizinhos desse pixel são verificados. Vizinhos que pertencem ao objeto na máscara (`1`) e ainda não possuem rótulo (`0`) recebem o identificador atual e são colocados na pilha.
4. A área é incrementada para cada pixel retirado da pilha.
5. Quando a pilha fica vazia, todos os pixels conectados à semente foram visitados e a área do objeto é retornada.

A implementação marca cada pixel na matriz de rótulos antes de adicioná-lo à pilha. Dessa forma, ele não é inserido novamente durante a busca. A vizinhança considera conexões horizontais, verticais e diagonais (oito vizinhos).

<img width="475" height="388" alt="Exemplo do processo de rotulagem dos componentes" src="https://github.com/user-attachments/assets/beaf8281-8a50-43c1-86fb-b76858cff7d1" />

### 4. Classificação por tamanho

A área retornada por `rotulaOBJ()` representa a quantidade de pixels que compõem o objeto detectado. A proposta é utilizar essa medida para estimar seu tamanho e classificá-lo em uma das quatro categorias previstas pelo trabalho:

| Categoria | Identificação utilizada no programa de testes |
|---|---|
| Moto | `moto` |
| Médio | `medio` |
| Longo | `longo` |
| Longo 2 | `longo2` |

A constante `AREA_MINIMA` foi definida para desconsiderar componentes pequenos, que podem ser causados por ruído. As faixas de área utilizadas para distinguir as categorias ainda precisam ser documentadas junto à implementação da classificação.

## Estado atual

Na versão presente no repositório, estão implementadas:

- criação da máscara binária por comparação com o *background*;
- limpeza da máscara com base nos oito vizinhos;
- busca por componentes ainda não rotulados;
- rotulagem dos componentes conectados utilizando uma pilha;
- cálculo da área de cada componente;
- geração de uma imagem de depuração da máscara.

Ainda falta concluir a etapa de classificação e contagem. Atualmente, o bloco de `procuraOBJ()` que deveria utilizar a área do componente está vazio, e o vetor `contagem` ainda não é atualizado. Além disso, `contaVeiculos()` retorna `0` ao final da execução. Portanto, embora a segmentação e a rotulagem estejam implementadas, a versão atual ainda não fornece a contagem final de veículos esperada pelo programa de testes.

## Documentação do código

### Constantes

| Constante | Valor | Descrição |
|---|---:|---|
| `LIMIAR_DIFERENCA` | `30` | Diferença mínima entre um canal do pixel da imagem e o canal correspondente do fundo para que o pixel possa ser considerado parte de um objeto. Na implementação, utiliza-se a maior diferença entre os três canais. |
| `MIN_VIZINHOS_BRANCOS` | `4` | Quantidade mínima de vizinhos brancos, entre os oito ao redor, para que um pixel permaneça branco depois da limpeza da máscara. |
| `AREA_MINIMA` | `30` | Área mínima prevista para que um componente seja considerado um objeto válido, evitando contabilizar ruídos. A filtragem ainda não está concluída. |
| `N_TIPOS_DE_VEICULOS` | `4` | Quantidade de categorias de veículos definidas em `trabalho3.h`. |

### Funções

| Função | Responsabilidade |
|---|---|
| `zeraContagem(int contagem[N_TIPOS_DE_VEICULOS])` | Inicializa todas as posições do vetor de contagem com zero. |
| `alocaMatrizInt(int altura, int largura)` | Aloca dinamicamente uma matriz de inteiros com as dimensões informadas. |
| `liberaMatrizInt(int** matriz, int altura)` | Libera a memória de uma matriz previamente alocada. |
| `criaMascaraBinaria(Imagem3C* img, Imagem3C* bg, int altura, int largura)` | Compara a imagem com o fundo e cria uma máscara composta por zeros e uns. |
| `limpaMascara(int** mascara, int altura, int largura)` | Reduz o ruído da máscara considerando a quantidade de vizinhos brancos de cada pixel. |
| `rotulaOBJ(int** mascara, int** rotulos, int altura, int largura, int linhaInicial, int colunaInicial, int id, int* pilha)` | Percorre um componente conectado, atribui seu identificador aos pixels e retorna sua área. |
| `procuraOBJ(int** mascara, int** rotulos, int altura, int largura, int* pilha, int* contagem)` | Percorre toda a máscara procurando pixels de objeto ainda não rotulados e inicia a rotulagem de cada componente encontrado. |
| `salvaMascaraDebug(int** mascara, int altura, int largura, char* nomeArquivo)` | Salva uma representação visual da máscara para auxiliar a depuração. |
| `contaVeiculos(Imagem3C* img, Imagem3C* bg, int contagem[N_TIPOS_DE_VEICULOS])` | Função principal. Coordena as etapas de segmentação, limpeza e rotulagem. A classificação e a contagem final ainda precisam ser implementadas. |

## Compilação e execução

O projeto utiliza **GCC** e **Make**. Para compilar, execute na raiz do repositório:

```bash
make
```

Para executar o programa de testes:

```bash
./programa
```

O programa gera imagens de teste, executa `contaVeiculos()` e compara os resultados com os valores esperados pelo gerador. Os resultados também são registrados em `out.txt`. A configuração atual do testador executa um caso de teste (`N_TESTES = 1`).

Para remover os arquivos gerados durante a compilação:

```bash
make clean
```

Durante a depuração, a implementação salva a máscara binária em `TesteMascaraBinaria.bmp`, permitindo inspecionar visualmente o resultado da segmentação.

## Limitações conhecidas

- Objetos que se tocam ou estão conectados diagonalmente podem ser identificados como um único componente, devido à conectividade de oito vizinhos.
- Os limiares utilizados na segmentação e na limpeza são fixos e podem exigir ajustes conforme as características das imagens.
- Alterações de iluminação entre o fundo e a imagem de entrada podem gerar diferenças que não correspondem a veículos.
- Os pixels da borda não passam pela etapa de limpeza da máscara.
- A classificação por área e a contagem final ainda não estão concluídas.

---

Projeto acadêmico desenvolvido em C para a disciplina de Fundamentos de Programação 1 — UTFPR, Campus Curitiba.
