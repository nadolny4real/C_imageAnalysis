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

