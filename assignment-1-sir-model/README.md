# Assignment 1: SIR epidemic model

Discrete, day-by-day simulation of an epidemic with the **SIR** model, which splits the population into three groups:

- **x**: susceptible
- **y**: infected
- **z**: recovered

Each day the values are updated as follows:

```
x(t+1) = x(t) − a·x(t)·y(t)
y(t+1) = y(t) + a·x(t)·y(t) − b·y(t)
z(t+1) = z(t) + b·y(t)
```

Here `a` is the infection rate and `b` the recovery rate. The simulation starts with a single infected person in a population of `N`.

## Input and output

The program reads `parametros_aaa.txt`, with one case per line in the format `N a b kmax`, where `kmax` is the number of days to simulate. For each line it writes to `resultadosG4.txt` the **day of peak infection** and the values of x, y and z on that day. Lines with invalid data are marked `ERRO`.

The `parametros_aaa.txt` file included here is an **example**, because the original test file was not part of the submission.

```
$ gcc -o sir main.c -lm && ./sir
$ cat resultadosG4.txt
1000 0.3000 0.1000 200 OK 41 0.3138 0.3127 0.3735
500 0.5000 0.2000 100 OK 24 0.3833 0.2499 0.3668
1000 0.0500 0.1000 300 OK 1 0.9990 0.0010 0.0000
-5 0.3 0.1 100 ERRO
2000 0.2500 0.0500 365 OK 49 0.1794 0.4923 0.3283
```

In the third case `a < b`, so the infection does not spread and the peak is on the first day.
