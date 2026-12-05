# Advent of Code · Dia 5 · OPERACIONS MICROONES

Una microones "fancy" mostra `0` i té botons estranys (l'entrada). Cal sumar tots els números **distints** que es poden obtenir amb **com a màxim 3 pulsacions**.

| Botó | Efecte |
|---|---|
| `[A]` | afegeix `A` al final (si és `0`, el substitueix) |
| `[*A]` | multiplica per `A` |
| `[/A]` | divideix per `A` (arrodonint cap avall) |
| `[A->B]` | canvia tots els `A` per `B` |
| `[oct]` | passa a octal |
| `[bksp]` | treu l'últim dígit (si només en té un, `0`) |

## Idea

Provar **totes les combinacions** de 1, 2 i 3 botons (força bruta: n³ combinacions) i guardar cada número alcançat en un `map<int,string>`. El `map` evita repetits (cada número compta un sol cop) i guarda també la seqüència de botons que el produeix.

## Com ho he fet

### Valor de la pantalla com a `string`
Treballo sempre amb `string`: afegir un dígit és `num + A`, `bksp` és `pop_back()` i `A->B` és recórrer els caràcters. Només converteixo a número (`stoi`) per multiplicar, dividir, passar a octal o guardar al `map`.

### `operation(num, boto)`
Rep el valor actual i un botó, i retorna el nou valor. Llegeix el botó caràcter a caràcter (sense els `[ ]`):
- Els dígits van a `A` (o a `B` després de `->`), amb `+=` per admetre més d'un dígit.
- La resta de caràcters determinen l'operació `op` (`*`, `/`, `-`, `o`, `b`). Per `oct` i `bksp` salto les lletres sobrants (`i += 2` / `i += 3`).
- Si `op == 0`, només hi ha `A`: s'afegeix al darrere (o substitueix el `0`).
- Si no, un `switch(op)` fa l'operació.

### Octal
Dividir entre 8 repetidament i posar cada residu **al davant**:
```cpp
while (n > 0) { r = to_string(n % 8) + r; n /= 8; }
```

### Tres bucles niuats
Una variable per nivell (`num1`, `num2`, `num3`), perquè cada nivell parteixi del resultat anterior **sense modificar-lo**:
```cpp
string num1 = operation("0", first);
for (j...) {
    string num2 = operation(num1, second);
    for (k...) {
        string num3 = operation(num2, third);
    }
}
```
A cada nivell: `if (solution.count(n) == 0) solution[n] = seqüència;`

### Resultat
Es recorre el `map` amb un iterador i se sumen les claus (`it->first`).

## Comprovació

Botons `[9] [*9] [/2] [1->9] [oct] [bksp]` → suma **4268**.

## Compilar i executar

```
g++ -o exe main.cpp
./exe
```

`input.txt` ha de tenir els botons separats per espais o salts de línia.

## Limitacions

- `A` i `B` de `->` són d'un sol dígit (`A[0]`, `B[0]`).
- `*` pot desbordar `int` amb números grans.
- `return 0;` en una funció que retorna `string` és incorrecte (cal `return "0";`).
- No hi ha control d'errors si el botó no té `[ ]`.
- Són n³ combinacions: va bé amb pocs botons.

## Què he après

- `stoi` / `to_string` per passar entre `string` i `int`.
- `switch` amb claus als `case` per poder declarar variables.
- Treballar amb `string` (`+=`, `pop_back`) en lloc de números.
- Una variable per nivell als bucles niuats per no sobreescriure valors.
- `map::count` per evitar repetits i iteradors per recórrer-lo.
- Passar a octal amb `% 8` i `/ 8`.