# Trabalho 1: Modelo epidemiológico SIR

Simulação discreta, dia a dia, de uma epidemia com o modelo **SIR**, que divide a população em três grupos:

- **x**: suscetíveis
- **y**: infetados
- **z**: recuperados

Em cada dia, os valores são atualizados assim:

```
x(t+1) = x(t) − a·x(t)·y(t)
y(t+1) = y(t) + a·x(t)·y(t) − b·y(t)
z(t+1) = z(t) + b·y(t)
```

Aqui, `a` é a taxa de infeção e `b` a taxa de recuperação. A simulação começa com uma única pessoa infetada numa população de `N` pessoas.

## Entrada e saída

O programa lê `parametros_aaa.txt`, com um caso por linha no formato `N a b kmax`, em que `kmax` é o número de dias a simular. Para cada linha escreve em `resultadosG4.txt` o **dia do pico de infeção** e os valores de x, y e z nesse dia. As linhas com dados inválidos ficam marcadas com `ERRO`.

O ficheiro `parametros_aaa.txt` incluído aqui é um **exemplo**, porque o ficheiro de teste original não fazia parte da entrega.

```
$ gcc -o sir main.c -lm && ./sir
$ cat resultadosG4.txt
1000 0.3000 0.1000 200 OK 41 0.3138 0.3127 0.3735
500 0.5000 0.2000 100 OK 24 0.3833 0.2499 0.3668
1000 0.0500 0.1000 300 OK 1 0.9990 0.0010 0.0000
-5 0.3 0.1 100 ERRO
2000 0.2500 0.0500 365 OK 49 0.1794 0.4923 0.3283
```

No terceiro caso, `a < b`, por isso a infeção não se espalha e o pico é logo no primeiro dia.
