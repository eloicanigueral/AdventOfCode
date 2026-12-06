# Advent of Code · Dia 6 · Trobar node del mig de la matriu/graella

Una graella quadrada de llums connectats ortogonalment, descrita per una llista de connexions (`7-8`, `5-7,6,2`...). Les connexions no tenen direcció. Cal trobar l'ID del llum que és **exactament al mig** de la graella.

## Idea

Cada llum té com a màxim 4 veïns, i només els interiors els tenen tots. Si vaig **pelant la graella per capes** (com una ceba), l'últim node que queda és el del mig.

1. Llegir les connexions i guardar, per cada llum, el conjunt dels seus veïns.
2. A cada ronda, apuntar els nodes amb menys de 4 veïns (la vora actual).
3. Esborrar-los del graf i treure'ls de la llista de veïns dels seus veïns, perquè aquests perdin una connexió.
4. Repetir mentre quedi més d'un node. El que queda és el del mig.

## Com ho he fet

### Estructura: `map<int, set<int>>`
Per cada node (clau), el `set` dels seus veïns. Es fa servir un `set` perquè una connexió pot sortir als dos sentits (`1-4` i `4-...`) i així no es compta dues vegades. El grau d'un node és `graella[n].size()`.

### Llegir l'entrada
Amb `getline`, `find` i `substr`:
```cpp
int nums = linia.find('-');
int primer = stoi(linia.substr(0, nums));   // ID abans del '-'

int i = nums + 1;
while (i < linia.size()) {
    nums = linia.find(',', i);              // següent coma des de i
    if (nums == string::npos) nums = linia.size();
    int b = stoi(linia.substr(i, nums - i)); // substr(inici, LLARGADA)
    graella[primer].insert(b);
    graella[b].insert(primer);               // l'aresta va als dos sentits
    i = nums + 1;
}
```

### Pelar la graella
```cpp
while (graella.size() > 1) {
    vector<int> borrar;
    for (map<int, set<int> >::iterator it = graella.begin(); it != graella.end(); it++)
        if (it->second.size() < 4) borrar.push_back(it->first);

    for (int i = 0; i < borrar.size(); i++) {
        int n = borrar[i];
        for (set<int>::iterator it = graella[n].begin(); it != graella[n].end(); it++)
            graella[*it].erase(n);   // treu n de la llista del veí
        graella.erase(n);
    }
}
cout << graella.begin()->first << endl;
```

- **Primer apuntar, després esborrar:** si s'esborra mentre es recorre el mapa, l'iterador deixa de ser vàlid.
- **`graella[*it].erase(n)`:** `*it` és l'ID d'un veí de `n`; `graella[*it]` és el seu conjunt de veïns, d'on es treu `n`. Així el seu grau baixa i a la ronda següent ja compta com a vora.

## Comprovació

Exemple de l'enunciat → **6**.

Graus abans de pelar: `1:3, 2:3, 3:2, 4:3, 5:3, 6:4, 7:2, 8:3, 9:3`. Només el 6 en té 4, així que és l'únic que sobreviu.

## Compilar i executar

```
g++ -o exe main.cpp
./exe
```

`input.txt` ha d'estar a la carpeta des d'on s'executa.

## Limitacions

- Suposa que la graella és quadrada, amb costat senar (si no, no hi ha "mig" exacte).
- `map<int, set<int>>` (amb `>>` junts) necessita C++11 o superior.

## Què he après

- `set`: conjunt sense repetits, ordenat (`insert`, `erase`, `size`).
- `map<int, set<int>>` per representar un graf (llista d'adjacència).
- `find(c, pos)` i `substr(inici, llargada)` per partir strings.
- Iteradors: `it->first`, `it->second`, `*it`.
- No esborrar d'un contenidor mentre es recorre: apuntar i esborrar després.
- Pensar en graus d'un graf en lloc de coordenades.