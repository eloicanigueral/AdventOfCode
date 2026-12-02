# Advent of Code

Solucions en C++, fetes sense ajuda de la IA

## Dies

[Dia 1](day01/) els 3 números més freqüents (`map` per comptar + `sort`)
[Dia 2](day02/) 6 waypoints (chars) i cada lletra entrada ens mou fins al següent waypoint (de la lletra corresponent) (recorregut circular amb `%` + greedy)
    - **Part 1:** calcular la distància total que fem -> avancem pas a pas fins trobar la lletra
    - **Part 2:** reordenar les lletres per el camí més llarg possible -> a cada pas triem la lletra que el fa avançar més lluny (distància 6, 5, 4...) i ja no la reutilitzo (comptador amb `map`)

## Compilar
Dins la carpeta:

```
g++ -o exe main.cpp
./exe
```

## Què vaig recordant

- `map`, `vector` i `sort`
- Llegir fitxers amb `ifstream`
- Bucles (`for`, `while`, `do while`) i `break`
- Algorismes greedy i recorreguts circulars