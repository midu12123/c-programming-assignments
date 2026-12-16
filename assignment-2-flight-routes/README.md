# Assignment 2: Flight route search

A command-line program that reads a database of airports and of flights from 10 European airlines. From that data it finds connections between two airports that are **direct, with 1 stopover or with 2 stopovers**.

## How it works

- Airports (`aeroportos.txt`) and each airline's flights (`rotas.txt`) are stored in **dynamic linked lists**. Each airline points to its own list of routes.
- The distance of each flight is computed from the airports' coordinates, as the great-circle arc on the Earth's sphere.
- For connections with stopovers, the program looks for intermediate airports where the connection is possible and adds up the flight distances.
- Results can be sorted by departure time or by total distance, in ascending or descending order.

## Build

```
make
```

## Usage

```
./rotas2024 -aeroportos               # list the airports
./rotas2024 -voos                     # list all flights
./rotas2024 <origin> <destination> -L <n>  # flights with n stopovers (0, 1 or 2)
```

Sorting options:
- `-TC`: by departure time
- `-TD`: by distance
- `-D`: descending order

## Example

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

## Files

```
main.c          Argument parsing and choice of search
functions.c     Linked lists, file reading, search, sorting and distance calculation
head.h          Data structures and prototypes
aeroportos.txt  Airports (ICAO, IATA, coordinates, city, time zone)
rotas.txt       Flights of each airline
Makefile
```
