# Advent of Code · Dia 3 · Mapa - Trobar "quadrats"

Un mapa és una graella amb arbres (`#`) i terra (`.`). Cal comptar quantes vegades hi ha 4 arbres exactament a les 4 cantonades d'un quadrat alineat amb els eixos.

## Idea

1. Llegir el mapa i guardar-lo en un `vector<char>` pla (mida `n*n`).
2. Per cada arbre, buscar un segon arbre a la **mateixa fila**, a la dreta. La distància entre tots dos és el costat del quadrat.
3. Baixar tantes files com el costat i mirar si les dues cantonades de sota també són arbres.

## Com ho he fet

### Mapa en un vector pla
La mida és `n = sqrt(map.size())`. Posició `i` → fila `i / n`, columna `i % n`.

### Moure's per la graella
- Anar a la dreta `j` caselles: `i + j`
- Baixar `j` files: `i + j*n` (una fila té `n` caselles, per això es multiplica per `n`)

```cpp
for (int j = 1; (i % mida) + j < mida; j++) {
    if (map[i+j] == '#') {
        int baix = j * mida;
        if (i + baix + j < mida*mida && map[i+baix] == '#' && map[i+baix+j] == '#')
            sum++;
    }
}
```

### Límits
- Dreta: la condició del `for` (`(i % mida) + j < mida`) evita sortir de la fila.
- Baix: `i + baix + j < mida*mida` evita sortir del mapa.

## Comprovació

| Mapa | Quadrats |
|---|---|
| `#...#` (4 cantonades) | 1 |
| `#..#/.##./.##./#..#` | 2 |
| `#.#.#` en graella 5x5 | 5 |
| 5x5 tot `#` | 30 |

## Errors que vaig tenir

- Baixar `d` files és `d*mida`, no `d*d`.
- Una fila de la graella és `mida` caselles, no `1`.

## Què he après

- Passar d'una graella 2D a un vector pla i tornar (`/` i `%`).
- Comprovar límits abans d'accedir a una posició.
- Un quadrat alineat queda definit per un costat: només cal buscar una parella horitzontal i mirar què hi ha a sota.