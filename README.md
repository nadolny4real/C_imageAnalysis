# Contador de veículos por subtração de fundo
 
Projeto desenvolvido em equipe para o terceiro trabalho da disciplina **ICSF13 — Fundamentos de Programação 1**, do primeiro período da UTFPR — Campus Curitiba (2026/2).
 
O objetivo do trabalho é implementar a função `contaVeiculos()`, que recebe uma imagem contendo veículos e a imagem correspondente do cenário de fundo (*background*). A partir da comparação entre as duas imagens, o programa identifica os veículos presentes, conta-os e os classifica de acordo com o tamanho.
 
<p align="center">
  <img width="35%" alt="Exemplo de imagem de entrada com veículos" src="https://github.com/user-attachments/assets/a9187250-10d0-422f-b275-4ebb33aef815" />
</p>
<p align="center"><em>Exemplo de imagem de entrada.</em></p>
 
## Sumário
 
1. [Como funciona](#como-funciona)
2. [Documentação do código](#documentação-do-código)
3. [Como compilar e executar](#como-compilar-e-executar)
4. [Estado atual](#estado-atual)
5. [Limitações conhecidas](#limitações-conhecidas)
6. [Equipe](#equipe)
 
## Como funciona
 
### 1. Máscara binária
 
Comparamos a imagem recebida com o fundo, pixel a pixel, para separar o que se manteve (fundo) do que mudou (objeto/veículo). O resultado é uma **máscara binária**: `1` para pixel que mudou e `0` para fundo.
 
<p align="center">
  <img width="60%" alt="Comparação entre a imagem original e o fundo separado" src="https://github.com/user-attachments/assets/6176236a-ccaf-4649-b225-5a301fc493b1" />
</p>
 
Testamos duas formas de decidir se um pixel mudou:
 
| Abordagem | Critério | Resultado |
|---|---|---|
| Média das diferenças | Média da diferença dos canais R, G e B | Muito ruído e lacunas dentro dos veículos |
| **Maior diferença (adotada)** | Maior diferença entre os canais R, G e B > `LIMIAR_DIFERENCA` | Bem menos ruído e máscara consistente |
 
**Por que a média falha:** se o veículo tem uma cor em que dois canais são parecidos com os do fundo e apenas um muda, a média "dilui" essa mudança e o pixel é tratado como fundo, mesmo sendo parte de um veículo. Com a maior diferença, basta um único canal mudar o suficiente.
 
<p align="center">
  <img width="45%" alt="Máscara binária com a média das diferenças" src="https://github.com/user-attachments/assets/1acfc08a-d6e9-44fd-ad8b-00eac264d99b" />
  <img width="45%" alt="Máscara binária obtida com a maior diferença entre canais" src="https://github.com/user-attachments/assets/fc9af849-b519-4a15-a14f-4344794e7d97" />
</p>
<p align="center"><em>Esquerda: máscara pela média dos canais. Direita: máscara pela maior diferença entre canais (adotada).</em></p>
 
<p align="center">
  <img width="35%" alt="Mascara binaria feita pela media" src="https://github.com/user-attachments/assets/d07fab98-10bc-4449-b1c8-448104b69cc3" />
  <img width="35%" alt="Mascara binária feita pela maior diferença" src="https://github.com/user-attachments/assets/df685635-33d6-4907-a2c0-b38a4714a3eb" />
</p>
 <p align="center"><em>Esquerda: máscara pela média dos canais. Direita: máscara pela maior diferença entre canais (adotada).</em></p>

### 2. Limpeza da máscara
 
Mesmo assim, sobram pixels errados na máscara. Para corrigir, percorremos a imagem decidindo cada pixel com base nos seus 8 vizinhos: um pixel fica branco (`1`) se **pelo menos `MIN_VIZINHOS_BRANCOS` (4) vizinhos forem brancos**; caso contrário, vira preto (`0`).
 
Detalhes da implementação:
 
- A leitura é feita na máscara original e a escrita em uma cópia, para que o resultado não dependa da ordem da varredura.
- Os pixels da borda não são alterados, pois não possuem os 8 vizinhos dentro da imagem.
 
<p align="center">
  <img width="48%" alt="Exemplo da contagem de vizinhos na limpeza da máscara" src="https://github.com/user-attachments/assets/cbee8bb7-dd58-49f9-9999-fcd254706382" />
  <img width="48%" alt="Teste máscara binária" src="https://github.com/user-attachments/files/36164435/TesteMascaraBinaria.bmp" />
</p>
 
### 3. Rotulagem dos objetos
 
Com a máscara limpa, é preciso identificar cada objeto individualmente. Para isso:
 
- `procuraOBJ()` percorre a máscara até encontrar um pixel `1` que ainda não tenha rótulo.
- Ao encontrar, chama `rotulaOBJ()`, que percorre **todo o objeto conectado** a partir desse pixel (a *semente*), rotula cada pixel com o id do objeto e calcula a **área** e a **bounding box** (menor/maior linha e coluna ocupadas pelo componente).
 
Além da área (quantidade de pixels do componente), a bounding box é útil porque guarda o tamanho externo do objeto: a largura da caixa é `maxC - minC + 1` e a altura é `maxL - minL + 1`. Mesmo quando a máscara fica com "buracos" internos, a caixa continua representando os limites ocupados pelo veículo.
 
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
2. Enquanto a pilha não estiver vazia, o pixel do topo é retirado, a área é incrementada, os limites da bounding box são atualizados e os 8 vizinhos são examinados.
3. Todo vizinho que seja `1` na máscara e ainda `0` na matriz de rótulos é rotulado e colocado na pilha.
4. Quando a pilha esvazia, o objeto inteiro foi percorrido e a área/bounding box são devolvidas.
 
Como o pixel é rotulado no momento em que entra na pilha, nenhum pixel é empilhado duas vezes. Por isso uma pilha de tamanho `altura × largura`, alocada uma única vez em `contaVeiculos()` e reaproveitada entre os objetos, é sempre suficiente.
 
<p align="center">
  <img width="45%" alt="Funcionamento da pilha na rotulagem de um objeto" src="https://github.com/user-attachments/assets/beaf8281-8a50-43c1-86fb-b76858cff7d1" />
</p>
 
### 4. Classificação por tamanho
 
A área devolvida por `rotulaOBJ()` é usada para classificar o veículo. Além da área, também usamos a **largura da bounding box (bbox)** do componente.
 
A bbox é calculada durante a rotulagem: ao visitar cada pixel do objeto, guardamos os limites `minL/maxL/minC/maxC`. No fim:
 
- `larguraCaixa = maxC - minC + 1`
- `alturaCaixa = maxL - minL + 1`
 
Por que a bbox foi necessária: alguns caminhões `longo2` têm cor parecida com a estrada, então parte dos pixels fica abaixo do limiar e não entra na máscara. Isso reduz a área (o componente fica "esburacado"), mas não divide o objeto nem muda muito seu tamanho externo. Nesses casos, um `longo2` podia cair na faixa de `longo` se a decisão fosse só pela área.
 
Regra de classificação adotada:
 
- `moto`: área entre 800 e 1499.
- `medio`: área entre 1500 e 7999.
- `longo2`: área ≥ 20000 **ou** largura da bbox ≥ 320 px (cobre o caso do longo2 com área reduzida).
- `longo`: área ≥ 8000 (demais casos grandes).
 
Antes de classificar, componentes com área menor que `AREA_MINIMA` ou com bbox muito pequena (`largura < 15` ou `altura < 15`) são descartados como ruído. Esse filtro por dimensão da bbox também removeu um falso positivo fino/comprido (ex.: 328×7 px, área 1231) que passava no mínimo de área.
 
Medidas observadas nos testes (aproximadas): `longo` largura ~278–280 px; `longo2` largura ~355–358 px; `medio` ~96–110 px; motos ~60×26 px.
 
---
 
## Documentação do código
 
### Constantes
 
| Constante | Valor | Descrição |
|---|---|---|
| `LIMIAR_DIFERENCA` | 30 | Diferença mínima entre um pixel da imagem e o mesmo pixel do fundo para que seja considerado parte de um veículo. |
| `MIN_VIZINHOS_BRANCOS` | 4 | Quantidade mínima de vizinhos brancos (entre os 8 ao redor) para que um pixel permaneça branco após a limpeza da máscara. |
| `AREA_MINIMA` | 300 | Área mínima para que um objeto seja considerado na contagem/classificação. Ajuda a descartar ruído pequeno. |
| `LARGURA_MINIMA_CAIXA` | 15 | Largura mínima da bounding box para aceitar o componente como veículo. |
| `ALTURA_MINIMA_CAIXA` | 15 | Altura mínima da bounding box para aceitar o componente como veículo. |
 
### Funções
 
| Função | Descrição |
|---|---|
| `int contaVeiculos(Imagem3C* img, Imagem3C* bg, int contagem[N_TIPOS_DE_VEICULOS])` | **Função principal.** Zera a contagem, cria e limpa a máscara, rotula os componentes, classifica os veículos e retorna o total (`contagem[0] + contagem[1] + contagem[2] + contagem[3]`). |
| `void zeraContagem(int contagem[N_TIPOS_DE_VEICULOS])` | Zera o vetor de contagem, garantindo que não contenha lixo de memória. |
| `int** alocaMatrizInt(int altura, int largura)` | Função auxiliar que aloca uma matriz de inteiros. |
| `void liberaMatrizInt(int** matriz, int altura)` | Libera (`free`) uma matriz alocada por `alocaMatrizInt()`. |
| `int** criaMascaraBinaria(Imagem3C* img, Imagem3C* bg, int altura, int largura)` | Cria a máscara binária comparando a imagem com o fundo (maior diferença entre canais). |
| `void limpaMascara(int** mascara, int altura, int largura)` | Remove grande parte do ruído da máscara usando a contagem de vizinhos brancos. |
| `int rotulaOBJ(int** mascara, int** rotulos, int altura, int largura, int linhaInicial, int colunaInicial, int id, int* pilha, int* minL, int* maxL, int* minC, int* maxC)` | Percorre um objeto conectado (DFS iterativa com pilha), rotula seus pixels, calcula a área e preenche a bounding box (min/max de linha e coluna). |
| `void procuraOBJ(int** mascara, int** rotulos, int altura, int largura, int* pilha, int* contagem)` | Percorre a máscara procurando pixels `1` ainda sem rótulo, chama `rotulaOBJ()` para cada novo objeto, aplica os filtros e chama a classificação. |
| `void classificaVeiculo(int *contagem, int area, int larguraCaixa)` | Classifica o componente por tipo (moto/médio/longo/longo2) usando área e largura da bbox. |
 
---
 
## Como compilar e executar
 
```bash
make
./programa
```
 
O `main.c` do repositório é o programa de testes: gera casos, compara com o gabarito e escreve `out.txt`. Para rodar mais casos, altere `N_TESTES` no `main.c` (e desative `SALVA_INTERMEDIARIOS` se for rodar muitos testes).
 
## Estado atual
 
### O que já foi feito
 
- Implementação do pipeline completo em `t3-2939800-2933284-2939851.c`: comparação com fundo, máscara binária, limpeza, rotulagem por componentes conectados (8 vizinhos, pilha iterativa), filtro por área/dimensão da bbox, classificação por tipo e retorno do total.
- Ajustes de calibração feitos durante os testes: `AREA_MINIMA` passou de 30 para 300 (reduz ruído pequeno) e as faixas de classificação foram ajustadas para remover buracos/sobreposição.
- Correção do caso dos caminhões `longo2` com área reduzida: a classificação passou a considerar também a largura da bbox.
- Correção de falso positivo no teste 128: um ruído fino/comprido (328×7, área 1231) entrava como moto; foi adicionado filtro mínimo de largura/altura da bbox (15×15).
- Correção do retorno de `contaVeiculos` para devolver a soma das contagens.
 
### Como foi o processo
 
Seguimos o guia em etapas: primeiro a máscara binária (`img` x `bg`), depois a limpeza, depois a rotulagem e, por fim, a classificação/contagem. A cada etapa testávamos com o `main.c` para ver se o comportamento fazia sentido antes de avançar. A rotulagem foi implementada com DFS iterativa (pilha explícita) para evitar recursão profunda, e a pilha foi reaproveitada com índice linear (`linha * largura + coluna`).
 
### Dificuldades encontradas
 
- **Escolha do critério da máscara:** a média dos canais "diluía" mudanças e gerava falhas; a maior diferença entre canais funcionou melhor.
- **Ruído na máscara:** mesmo com a máscara binária, sobravam pixels isolados; a limpeza por vizinhança ajudou, mas exigiu cuidado para não depender da ordem de varredura (uso de máscara auxiliar).
- **Caminhões longo2 classificados como longo:** alguns `longo2` tinham cor parecida com a estrada, então perdiam pixels na máscara e a área caía. A bbox resolveu porque o tamanho externo continuava correto.
- **Falso positivo de moto (teste 128):** um artefato fino/comprido passou pelo mínimo de área; o filtro por dimensões mínimas da bbox removeu esse caso.
- **Retorno da função:** o total detectado dependia do valor retornado por `contaVeiculos`; ao retornar a soma das contagens, o total passou a bater com a classificação.
- **Calibração de limiares:** os limites (diferença, vizinhos, área mínima e faixas) precisaram ser validados com vários testes, pois mudanças pequenas podiam criar falsos positivos ou perdas.
 
---
 
## Limitações conhecidas
 
- Veículos que se tocam na imagem podem formar um único componente conectado e ser contados como um só.
- `LIMIAR_DIFERENCA`, `MIN_VIZINHOS_BRANCOS`, `AREA_MINIMA` e as faixas de classificação são valores fixos; mudanças fortes de iluminação ou cores muito próximas ao fundo podem exigir ajuste.
- A limpeza da máscara não altera os pixels da borda da imagem.
 
---
 
## Equipe
 
- João Vitor Nadolny
- Lucas Costa de Souza
- Sophia Bogeski Golpian
 
