# Advent of Code · Dia 2 · Waypoints

Un robot es mou per un cercle de 6 waypoints (`r o y g b v`) i comença a `r`. Cada lletra de la seqüència l'avança fins al següent waypoint d'aquell color.

- **Part 1:** distància total seguint la seqüència en ordre.
- **Part 2:** es poden reordenar les lletres; cal la distància total màxima (a cada pas, la lletra que el fa avançar més lluny).

## Part 1

### Idea
1. Llegir la seqüència com un `string` (`cin >> input`).
2. Per cada lletra, avançar pel cercle fins trobar-la.
3. Sumar tots els passos (`cnt`).

### El cercle
Un array `char waypoint[6]` guarda l'ordre. Quan `pos` arriba a 6 torna a 0.

### Cerca amb `do while`
```cpp
do {
    pos++;
    if (pos == 6) pos = 0;
    cnt++;
} while (waypoint[pos] != input[llegit]);
```
`do while` perquè **la posició actual no compta**: primer s'avança i després es comprova. Així, dues lletres iguals seguides (`bb`) fan una volta sencera (6 passos), i si comença a `r` i la primera lletra és `r`, també en fa 6.


## Part 2

### Idea
No cal reordenar res ni construir cap string nou: només decidir, a cada pas, la millor lletra que encara queda.

1. Comptar quantes vegades surt cada color.
2. Per cada lletra, provar distàncies de 6 a 1: la distància `d` porta a `waypoint[(pos + d) % 6]`.
3. Agafar la primera `d` on aquell color encara tingui lletres disponibles: restar 1 al comptador, sumar `d` al total i moure `pos`.

### Comptar colors amb `map`
```cpp
map<char,int> ordered;
for (char c : input) ordered[c]++;
```
La clau és la **lletra** i el valor, quantes en queden.

### Cerca de la millor lletra
```cpp
for (int j = 6; j > 0; j--) {
    char c = waypoint[(pos + j) % 6];
    if (ordered[c] > 0) {
        ordered[c]--;
        cnt += j;
        pos = (pos + j) % 6;
        break;
    }
}
```
Amb `j = 6`, `(pos+6)%6 == pos`: és la mateixa lletra on ja som (distància màxima). El `break` només surt del `for` de `j`, i `llegit++` va **fora** d'aquest `for`: cada volta consumeix una lletra.

### Comprovació

| Entrada | Resultat |
|---|---|
| `rybryb` | 32 |
| `vrvbvg` | 33 |
| `groovyyoyo` | 55 |
| `roygbvroygbvroygbv` | 103 |

## Compilar i executar

```
g++ -o exe main.cpp      # part 1
g++ -o exe2 main2.cpp    # part 2
```
Escriu la seqüència i prem Enter.

## Què he après

- Recórrer un `string` per índex.
- `while` vs `do while` (comprovar després d'avançar).
- Recorregut circular amb `if (pos == 6) pos = 0;` o `%`.
- `map<char,int>` com a comptador (la clau és la lletra).
- Greedy: triar sempre la millor opció local.
- `break` només surt del bucle més intern.