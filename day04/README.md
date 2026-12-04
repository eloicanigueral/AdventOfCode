# Advent of Code · Dia 4 · Buscar Sanefa

Cada línia és un barcode de colors (`r o y g b v`) on alguns colors estan il·legibles (`?`). La impressora repeteix una seqüència d'instruccions fins a assolir la llargada del barcode. Cal trobar la seqüència **més curta** per cada barcode (els `?` poden ser qualsevol color) i sumar-ne les llargades.

## Idea

Buscar la **sanefa** més curta que, repetida, encaixa amb tots els colors coneguts.

1. Llegir tots els barcodes de `input.txt`.
2. Per cada barcode, anar llegint lletra a lletra i guardar el que porto llegit.
3. Mantenir una llargada mínima de sanefa (`m_min`, comença a 1).
4. A cada lletra nova, comprovar si la sanefa de llargada `m_min` encaixa amb **tot** el llegit. Si no, `m_min++` i tornar a comprovar des de zero.
5. Al final de la línia, sumar `m_min` al total.

## Com ho he fet

### Llegir l'entrada
`ifstream` + `while (f >> in)` guarda cada barcode en un `vector<string>`.

### Variables per barcode
- `senefa`: el que porto llegit (amb els `?`).
- `m_act`: índex de la lletra que llegeixo (comença a 0).
- `m_min`: llargada mínima de la sanefa (comença a 1: com a mínim hi ha una lletra, i `% 0` no es pot fer).

### El truc: `patro` i `j % m_min`
Si la sanefa té llargada `m_min`, la posició `j` del barcode ha de ser igual a la posició `j % m_min` de la sanefa (perquè es repeteix).

`patro` és la sanefa que vaig descobrint: `m_min` caselles, totes a `?` ("encara no sé quina lletra va aquí"). Per cada lletra del barcode:
- Si és `?`: s'ignora.
- Si la casella `patro[j % m_min]` és buida: hi guardo la lletra.
- Si ja hi ha la mateixa lletra: correcte.
- Si ja hi ha una lletra diferent: contradicció, aquesta `m_min` no val.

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

El `patro` es crea **dins** del `do while` perquè quan `m_min` canvia cal tornar a començar de zero.

### `do while`
Repeteix la comprovació fins que `m_min` és vàlida. Sempre acaba: amb `m_min` igual a la llargada llegida no hi pot haver contradicció.

### Els `?`
No cal "resoldre'ls". Una posició amb `?` simplement no imposa cap lletra; si més endavant una altra posició amb el mateix residu té una lletra, el `?` passa a valer aquella lletra.

## Exemple: `?rv`

| Llegit | `m_min` | `patro` |
|---|---|---|
| `?` | 1 | `?` |
| `?r` | 1 | `r` |
| `?rv` | 1 → 2 | amb 1: `v` ≠ `r`, falla. Amb 2: `vr` |

Resultat: 2 (`vr` → `vrv`).

## Comprovació

| Barcode | Mínim |
|---|---|
| `rgbrgbrgbr` | 3 |
| `?rv` | 2 |
| `o??v???y` | 5 |
| `??bg?v??` | 4 |
| `??b?????` | 1 |
| `???` | 1 |
| **Total** | **16** |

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
- Que un enfocament incremental és vàlid si, quan falla, es recomprova tot des de zero.
- Que no calia backtracking ni recursivitat.

## Notes

- No és l'enfocament més eficient (recomprova tot el prefix a cada lletra), però és correcte i prou ràpid.
- Una alternativa és provar cada llargada `p = 1, 2, 3...` directament sobre el barcode sencer.

# Advent of Code · Dia 4 · Part 2

Ara tots els barcodes s'ajunten en **un sol string gegant** i cal trobar la sanefa més curta que, repetida, el reprodueix (els `?` poden ser qualsevol color). La resposta és la llargada d'aquesta sanefa.

## Diferència amb la part 1

- Part 1: un `vector<string>`, una sanefa per cada barcode i es sumen les llargades.
- Part 2: un únic string, una sola sanefa i el resultat és directament `m_min`.

## Com ho he fet

### Ajuntar l'entrada
```cpp
string p, in;
while (f >> in) p += in;
```
`+=` enganxa cada línia al final de `p`. No fa falta separador: ara és un sol barcode.

### Buscar la sanefa
Mateixa idea que la part 1:
- `m_act`: índex de la lletra que llegeixo.
- `m_min`: llargada mínima de la sanefa (comença a 1).
- `patro`: una lletra per posició de la sanefa, inicialment `?` ("encara no ho sé").

Per cada lletra nova es comprova tot el llegit: la posició `j` ha de coincidir amb `patro[j % m_min]`. Si hi ha contradicció, `m_min++` i es torna a comprovar des de zero. Els `?` s'ignoren.

### Resultat
Al final, `m_min` és la mida mínima de la sanefa de tot el string.

## Compilar i executar

```
g++ -o exe main.cpp
./exe
```

`input.txt` ha d'estar a la carpeta des d'on s'executa.

## Eficiència

Funciona, però és **lent** amb l'string gran:
- A cada lletra es recomprova tot el prefix (quadràtic).
- El `cout` dins el bucle imprimeix `m_min` lletres a cada volta, i això és el que més tarda.

Possibles millores:
- Treure el `cout` de dins el bucle (només imprimir al final).
- Mantenir `patro` entre voltes i comprovar només la lletra nova (`patro[m_act % m_min]`), reconstruint-lo només quan hi ha contradicció.
- Usar `p[j]` directament en lloc de la còpia `senefa`.

## Què he après

- Concatenar strings amb `+=`.
- Reaprofitar una solució per a un problema lleugerament diferent.
- Que el codi correcte pot ser massa lent, i que la impressió per pantalla també té cost.