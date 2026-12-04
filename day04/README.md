# Advent of Code · Dia 4 · Buscar Sanefa

Cada barcode és una llista de colors (`r o y g b v`) amb alguns `?` il·legibles. La impressora repeteix una seqüència d'instruccions fins arribar a la llargada del barcode. Cal trobar la seqüència **més curta** (els `?` poden ser qualsevol color).

- **Part 1:** un barcode per línia; sumar les llargades mínimes de tots.
- **Part 2:** tots els barcodes ajuntats en un sol string; una única sanefa mínima.

## Idea (comuna)

Buscar la **sanefa** més curta que, repetida, encaixa amb tots els colors coneguts.

1. Llegir l'entrada de `input.txt`.
2. Anar llegint lletra a lletra i guardar el que porto llegit (`senefa`).
3. Mantenir una llargada mínima (`m_min`, comença a 1: no pot ser 0, i `% 0` no es pot fer).
4. A cada lletra nova, comprovar si una sanefa de llargada `m_min` encaixa amb **tot** el llegit. Si no, `m_min++` i recomprovar des de zero.

## El truc: `patro` i `j % m_min`

Si la sanefa té llargada `m_min`, la posició `j` ha de ser igual a la posició `j % m_min` de la sanefa (perquè es repeteix).

`patro` és la sanefa que vaig descobrint: `m_min` caselles a `?` ("encara no sé quina lletra va aquí"). Per cada lletra:
- `?`: s'ignora.
- Casella buida: hi guardo la lletra.
- Mateixa lletra: correcte.
- Lletra diferent: contradicció, aquesta `m_min` no val.

```cpp
patro = vector<char>(m_min, '?');
for (int j = 0; j <= m_act && sen; j++) {
    char c = senefa[j];
    if (c != '?') {
        int z = j % m_min;
        if (patro[z] == '?') patro[z] = c;
        else if (patro[z] != c) sen = false;
    }
}
if (!sen) m_min++;
```

El `patro` es crea **dins** del `do while` perquè quan `m_min` canvia cal començar de zero. El `do while` sempre acaba: amb `m_min` igual a la llargada llegida no hi pot haver contradicció.

### Exemple: `?rv`

| Llegit | `m_min` | `patro` |
|---|---|---|
| `?` | 1 | `?` |
| `?r` | 1 | `r` |
| `?rv` | 1 → 2 | amb 1: `v` ≠ `r`, falla. Amb 2: `vr` |

Resultat: 2 (`vr` → `vrv`).

## Part 1

`while (f >> in)` guarda cada barcode en un `vector<string>`. Per cada barcode es reinicien `senefa`, `m_act` (a 0) i `m_min` (a 1), i al final es fa `total += m_min`.

| Barcode | Mínim |
|---|---|
| `rgbrgbrgbr` | 3 |
| `?rv` | 2 |
| `o??v???y` | 5 |
| `??bg?v??` | 4 |
| `??b?????` | 1 |
| `???` | 1 |
| **Total** | **16** |

## Part 2

Mateix algorisme, però l'entrada s'ajunta en un sol string:

```cpp
string p, in;
while (f >> in) p += in;
```

Només hi ha una sanefa, així que el resultat és directament `m_min`.

**Eficiència:** és **lent** amb l'string gran: es recomprova tot el prefix a cada lletra (quadràtic) i el `cout` dins el bucle imprimeix `m_min` lletres a cada volta.

Millores possibles:
- Treure el `cout` del bucle.
- Mantenir `patro` entre voltes i comprovar només `patro[m_act % m_min]`, reconstruint-lo només quan hi ha contradicció.
- Usar `p[j]` en lloc de la còpia `senefa`.

## Compilar i executar

```
g++ -o exe main.cpp
./exe
```

`input.txt` ha d'estar a la carpeta des d'on s'executa.

## Què he après

- Recórrer un `string` amb `.size()` i índex.
- Recompondre una sanefa amb `j % m_min`.
- Un vector auxiliar (`patro`) per recordar què sé de cada posició.
- Concatenar strings amb `+=`.
- Que un enfocament incremental és vàlid si, quan falla, es recomprova tot des de zero (no calia backtracking).
- Que el codi correcte pot ser massa lent, i que imprimir també té cost.