# Advent of Code · Dia 1 Els 3 números més freqüents

Troba els 3 números que apareixen més vegades i multiplica'ls.

## Idea

1. Llegir els números del fitxer `input.txt`.
2. Comptar quantes vegades surt cada número.
3. Ordenar-los per nombre d'aparicions (de més a menys).
4. Multiplicar els 3 primers.

## Com ho he fet

### Llegir l'entrada
`ifstream` (de `<fstream>`) obre el fitxer i `f >> x` llegeix un número cada cop, igual que `cin >> x`. Es guarden en un `vector<int>`.

```cpp
ifstream f("input.txt");
while (f >> x) nums.push_back(x);
```

### Comptar amb `map`
Un `map<int, int>` guarda parelles *número → vegades que apareix*. Amb `result[nums[i]]++`, si la clau no existeix es crea amb valor 0 i s'incrementa; així no cal comprovar res.

### Ordenar
El `map` sempre està ordenat per **clau**, no pel comptador, i no es pot reordenar. Per això el copio a un `vector<pair<int,int>>` i faig `sort` amb una funció personalitzada: primer per aparicions (descendent) i, en cas d'empat, pel número (ascendent).

### Multiplicar
Un cop ordenat, els 3 primers elements són els més freqüents: `v[0].first * v[1].first * v[2].first`.

## Compilar i executar

```
g++ -o exe main.cpp
./exe
```

`input.txt` ha d'estar a la carpeta des d'on s'executa el programa.

## Què he après

- `map` per comptar freqüències i per què no es pot ordenar per valor.
- Llegir fitxers amb `ifstream`.
- `sort` amb una lambda com a comparador.