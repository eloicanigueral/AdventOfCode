# Advent of Code

Solucions en C++, fetes sense ajuda de la IA

Segur que no són les solucions més òptimes ni eficients, però estic satisfet que han sortit de pensar i raonar, i no de preguntar a una màquina perquè ho resolgui per mi
(Els README.md si que estan vibe-coded :(  (però revisats i arreglats), més que res per en un futur accedir-hi i saber que què anava cada dia...)

## Dies

- [Dia 1](day01/) els 3 números més freqüents (`map` per comptar + `sort`) (llegim d'un fitxer)
- [Dia 2](day02/) 6 waypoints (chars) i cada lletra entrada ens mou fins al següent waypoint (de la lletra corresponent) (recorregut circular amb `%` + greedy)
    - **Part 1:** calcular la distància total que fem -> avancem pas a pas fins trobar la lletra (llegim d'un string)
    - **Part 2:** reordenar les lletres per el camí més llarg possible -> a cada pas triem la lletra que el fa avançar més lluny (distància 6, 5, 4...) i ja no la reutilitzo (comptador amb `map`)
- [Dia 3](day03/) graella d'arbres (`#`): comptar quadrats alineats amb els eixos. Cerco parelles d'arbres a la mateixa fila i miro si a sota, a la mateixa distància, n'hi ha dues més. Mapa guardat en un vector pla (`fila = i / n`, `col = i % n`) (llegim per caràcters fins trobar '!')
- [Dia 4](day04/): trobar la sanefa més curta que els reprodueix repetida, son barcodes de colors amb `?` com a "comodins"
  - **Part 1:** una sanefa per barcode, es sumen les llargades. Vaig llegint lletra a lletra i, si la llargada actual no encaixa, l'augmento i recomprovo. `patro` guarda una lletra per posició (`j % llargada`) i els `?` s'ignoren
  - **Part 2:** tots els barcodes s'ajunten en un sol string (`+=`) i es busca una única sanefa mínima. Mateix algorisme, però lent
- [Dia 5](day05/): microones amb botons estranys (`[A]`, `*`, `/`, `->`, `oct`, `bksp`). Suma dels números distints assolibles amb màxim 3 pulsacions. Força bruta amb 3 bucles niuats, el valor es guarda com a `string` i els resultats en un `map` per evitar repetits
- [Dia 6](day06/): graella de llums connectats, trobar el del mig. Guardo cada llum amb el seu conjunt de veïns (`map<int, set<int>>`) i vaig pelant la vora (nodes amb menys de 4 veïns) fins que en queda un

## Compilar
Dins la carpeta del dia:

```
g++ -o exe main.cpp
./exe
```

## Què vaig recordant

- `map` (d1, d2.2), `vector` (d1, d3) i `sort` (d1)
- Llegir fitxers amb `ifstream` (d1)
- Bucles (`for`, `while`, `do while`) i `break` (d2)
- Algorismes greedy i recorreguts circulars (d2)
- Graelles 2D en un vector pla (`/` i `%`) (d3)
- `string` amb `.size()`, `+=`, i patrons que es repeteixen amb `%` (d4)
- `stoi`, `to_string`, `switch` i `map::count` (d5)
- `set`, `map<int, set<int>>`, `find`/`substr` i esborrar de contenidors amb cura (d6)