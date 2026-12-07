Este projeto foi criado para ser o terceiro projeto do primeiro período da disciplina de programação na UTFPR campus Curitiba, criador por x y z, o objetivo principal deste projeto é implementar uma função principal (além de funções auxiliares da principal) que recebe uma imagem 
gerada aleatóriamente por outras partes do programa, e conta quantos veículos tem na imagem, além de classificar eles por tamanho. exemplo de imagem:

<img width="35%" alt="image" src="https://github.com/user-attachments/assets/a9187250-10d0-422f-b275-4ebb33aef815" />


Para isso, minha equipe pensou em uma abordagem interessante: Criamos uma máscara binária da imagem original, para saber o que era objeto ou fundo, fizemos uma comparação pixel a pixel da imagem final recebida, e do background separado:

<img width="476" height="241" alt="image" src="https://github.com/user-attachments/assets/6176236a-ccaf-4649-b225-5a301fc493b1" />


Para separar pixel que se manteve (fundo) de pixel que mudou (objeto/veículo) testamos duas opções, a primeira, consistia em tirar a média da diferença entre os canais (RGB) de cada pixel. Este método resultou em muito ruído na imagem, além de lacunas nos objetos:

[Exemplo de imagem com a média da diferença]


Então, fomos para a segunda abordagem, onde pegaríamos a maior diferença entre os canais, assim detectando um pixel que mudou para uma cor onde dois dos canais fossem parecidos com o fundo, mas um deles não, no método da média, isso resultaria em "fundo" mesmo sendo veículo.
Dessa forma, conseguimos tirar bastante ruido da imagem, e ter algo muito mais consistênte.

<p align="center">
  <img width="45%" alt="image" src="https://github.com/user-attachments/assets/df685635-33d6-4907-a2c0-b38a4714a3eb" />
  <img width="35%" alt="WhatsApp Image" src="https://github.com/user-attachments/assets/fc9af849-b519-4a15-a14f-4344794e7d97" />
</p>


Em seguida, criamos um método para percorrer a imagem "limpando" ela, tentando acertar mais o que é cada pixel baseado nos seus vizinhos, por exemplo: se a maioria dos vizinhos de um pixel for 0 (preto) provavelmente aquele pixel também deveria ser, então, ele é alterado.

<img width="558" height="360" alt="image" src="https://github.com/user-attachments/assets/cbee8bb7-dd58-49f9-9999-fcd254706382" />

[Exemplo da máscara binária já limpa]


Com a máscara já limpa, o próximo passo era rotular cada um dos objetos, para isso, criamos a procuraOBJ() que vai criar uma cópia da mascara, e percorrer até encontrar uma coordenada de uma imagem que não esteja rotulada, quando isso acontecer, essa função vai chamar outro método chamado rotulaOBJ(), que vai percorrer todo o objeto, com um método de pilha, este método recebe a coordenada de uma semente através de um achatamento de array:

<img width="351" height="84" alt="image" src="https://github.com/user-attachments/assets/53a3551d-2ed5-423b-9a0b-e15297874eaf" />


Então, a pilha salva um dos pixeis na matriz rotulada, e salva os vizinhos que ainda precisam ser rotulados (vizinhos que sejam 1 na máscara, mas 0 na matriz rotulada) e coloca nessa pilha (como uma pilha de pratos mesmo), Onde o ultimo objeto colocado, é o primeiro que ela "tira", alterando ele e salvando seus vizinhos, além de incrementar a área descoberta, para a próxima checagem, isto está em um loop que só termina de rodar quando a pilha está vazia.

<img width="475" height="388" alt="image" src="https://github.com/user-attachments/assets/beaf8281-8a50-43c1-86fb-b76858cff7d1" />


Com o retorno da área, podemos classificar o objeto de acordo com seu tamanho estimado. 

[Exemplo do método classificaVeículo]

Documentação do código:

#define LIMIAR_DIFERENCA 30 -  Diferenca minima entre um pixel da imagem e o mesmo pixel do fundo para qu ele seja considerado parte de um veiculo.

#define MIN_VIZINHOS_BRANCOS 4 - Quantidade minima de vizinhos brancos (entre os 8 ao redor) para que um pixel permaneca branco depois da limpeza da mascara.

#define AREA_MINIMA 30 - /*Feito para impedir que contabilizemos ruido na hora de receber um objeto*/

void zeraContagem (int contagem [N_TIPOS_DE_VEICULOS]); - //Garante que a contagem de veiculos vai chegar zerada, para termos certeza que nao vamos retornar lixo.

int** alocaMatrizInt (int altura, int largura); - função auxiliara para alocar uma matriz. 

void liberaMatrizInt (int** matriz, int altura); - da free em uma matriz alocada.

int** criaMascaraBinaria (Imagem3C* img, Imagem3C* bg, int altura, int largura); - responsável por recriar a imagem apenas usando 0s e 1s.

void limpaMascara (int** mascara, int altura, int largura); - limpa a maioria dos ruidos da máscara binária.

int rotulaOBJ (int** mascara, int** rotulos, int altura, int largura, int linhaInicial, int colunaInicial, int id, int* pilha); - vai percorrer o objeto, salvar ele na matriz de rótulos e devolver sua área.

void procuraOBJ(int** mascara, int** rotulos, int altura, int largura, int* pilha, int* contagem); - vai percorrer toda a máscara procurando por um pixel 1 que seja 0 na matriz de rótulos.

void salvaMascaraDebug (int** mascara, int altura, int largura, char* nomeArquivo); - Cria uma representação visual da máscara binária para conferirmos se os testes estão sendo consistêntes.

int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS]); - Função principal, que vai retornar uma matriz de classificações de veículos.
