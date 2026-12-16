# Trabalho 2: Pesquisa de rotas aéreas

Programa de linha de comandos que lê uma base de dados de aeroportos e de voos de 10 companhias aéreas europeias. Com esses dados, encontra ligações entre dois aeroportos **diretas, com 1 escala ou com 2 escalas**.

## Como funciona

- Os aeroportos (`aeroportos.txt`) e os voos de cada companhia (`rotas.txt`) são guardados em **listas ligadas dinâmicas**. Cada companhia aponta para a sua própria lista de rotas.
- A distância de cada voo é calculada a partir das coordenadas dos aeroportos, como o arco de círculo máximo na esfera terrestre.
- Nas ligações com escala, o programa procura aeroportos intermédios onde é possível fazer a ligação e soma as distâncias dos voos.
- Os resultados podem ser ordenados por hora de partida ou por distância total, em ordem crescente ou decrescente.

## Compilar

```
make
```

## Utilização

```
./rotas2024 -aeroportos               # lista os aeroportos
./rotas2024 -voos                     # lista todos os voos
./rotas2024 <origem> <destino> -L <n>  # voos com n escalas (0, 1 ou 2)
```

Opções de ordenação:
- `-TC`: por hora de partida
- `-TD`: por distância
- `-D`: ordem decrescente

## Exemplo

```
$ ./rotas2024 LIS ATH -L 1 -TC
IB3107 LIS 06:30 MAD 09:00 DISTANCIA = 514.2
IB3150 MAD 10:35 ATH 15:10 DISTANCIA = 2380.8
Distancia total = 2895.0

EZ7651 LIS 07:05 MAD 09:20 DISTANCIA = 514.2
IB3150 MAD 10:35 ATH 15:10 DISTANCIA = 2380.8
Distancia total = 2895.0
...
```

## Ficheiros

```
main.c          Leitura dos argumentos e escolha da pesquisa
funcoes.c       Listas ligadas, leitura dos ficheiros, pesquisa, ordenação e cálculo de distâncias
head.h          Estruturas de dados e protótipos
aeroportos.txt  Aeroportos (ICAO, IATA, coordenadas, cidade, fuso horário)
rotas.txt       Voos de cada companhia aérea
Makefile
```
