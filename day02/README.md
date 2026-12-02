# Advent of Code · Dia 2 · Waypoints

Un robot es mou per un cercle de 6 waypoints (`r o y g b v`). Donada una seqüència de colors, calcula quants passos fa en total per visitar-los en ordre.

## Idea

1. Llegir la seqüència com un `string`.
2. Per cada lletra, avançar pel cercle fins trobar el waypoint següent amb aquell color.
3. Sumar tots els passos.

## Com ho he fet

### Llegir l'entrada
`cin >> input` guarda tota la seqüència en un `string`. Es recorre amb `input[llegit]` i el bucle acaba amb `input.size()`, així no depèn d'una mida fixa.

### El cercle de waypoints
Un array `char waypoint[6]` guarda l'ordre. Quan `pos` arriba a 6 torna a 0, així el recorregut és circular.

### Cerca amb `do while`
```cpp
do {
    pos++;
    if (pos == 6) pos = 0;
    cnt++;
} while (waypoint[pos] != input[llegit]);
```
He fet servir `do while` perquè **la posició actual no compta**: primer s'avança i després es comprova. Així, dues lletres iguals seguides (`bb`) fan una volta completa (6 passos), i si el robot comença a `r` i la primera lletra és `r`, també en fa 6 en lloc de 0.

### Pas final
`cnt` acumula els passos de totes les lletres i s'imprimeix al final.

## Compilar i executar

```
g++ -o exe main.cpp
./exe
```
Escriu la seqüència (per exemple `rbvyg`) i prem Enter.

## Part 2

Variant on el robot ha de moure's **el més lluny possible** en cada pas: si és a una posició amb el color que toca, ha de saltar a la mateixa lletra (volta sencera); si no, tria el waypoint que estigui més lluny, en l'ordre `r → v → b → g...`. És una manera deliberadament "ineficient" de moure's. Implementat a `main2.cpp`.

## Què he après

- `string` i com recórrer'l per índex.
- Diferència entre `while` i `do while` (quan cal comprovar després d'avançar).
- Fer un recorregut circular amb `if (pos == 6) pos = 0;` (o `%`).
- `break` només surt del bucle més intern.

Part 2 · Waypoints (el més lluny possible)

Mateix cercle de 6 waypoints (`r o y g b v`), però ara es pot **reordenar** el programa. Truc dels elfs: a cada pas, el robot ha d'executar la instrucció que el faci avançar **més lluny**. Es demana la distància total partint de `r`.

## Idea

No cal reordenar res ni construir cap string nou. Només cal decidir, a cada pas, quina és la millor lletra que encara queda.

1. Comptar quantes vegades surt cada color.
2. Repetir tantes vegades com lletres hi hagi:
   - Provar distàncies de 6 a 1.
   - La distància `d` porta a la posició `(pos + d) % 6`.
   - Agafar la primera `d` on aquell color encara tingui lletres disponibles.
3. Gastar-la: restar 1 al comptador, sumar `d` al total i moure `pos`.

## Com ho he fet

### Comptar colors amb `map`
```cpp
map<char,int> ordered;
for (char c : input) ordered[c]++;
```
La clau és la **lletra** i el valor, quantes en queden. "Marcar una lletra com a usada" = decrementar el comptador.

### Cercle amb `%`
`(pos + j) % 6` dóna la posició a `j` passos, tornant a 0 quan passa de 5. Amb `j = 6`, `(pos+6)%6 == pos`: és la mateixa lletra on ja som (distància 6, la màxima).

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
Es proven les distàncies de més a menys i, a la primera que té lletres disponibles, es gasta i es surt amb `break` (que només surt del `for` de `j`).

### Un cop per lletra
`llegit++` va **fora** del `for` de distàncies: cada volta del `while` consumeix exactament una lletra.

## Comprovació amb exemples

| Entrada | Resultat esperat |
|---|---|
| `rybryb` | 32 |
| `vrvbvg` | 33 |
| `groovyyoyo` | 55 |
| `roygbvroygbvroygbv` | 103 |

## Compilar i executar

```
g++ -o exe2 main2.cpp
./exe2
```
Escriu la seqüència i prem Enter.

## Què he après

- Fer servir `map<char,int>` com a comptador (la clau és la lletra, no l'índex).
- Recórrer un cercle amb `%`.
- Resoldre un problema "avariciós" (greedy): triar sempre la millor opció local sense reordenar res.
- Que `break` només surt del bucle més intern.
- Que cal posar cada increment (`llegit++`) al bucle correcte.