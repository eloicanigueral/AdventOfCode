#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
vector<char> map;

int main() {
    char line;
    cin>>line;
    while (line != '!'){ //i dont like this but its the only way i have to finish... (or reading a file as in day 01)
        map.push_back(line);
        cin>>line;
    };

    int mida = sqrt(map.size()); //the map total size is size*size, so the squareroot returns one simple size 
    cout<<"La mida del mapa és: "<<mida<<endl;
    int sum=0;

    for (int i=0; i<map.size(); i++){ //passa per tots els elements de la llista (la ultima fila la podriem evitar... amb un -1? o no cal?) === posicio absoluta en el vector
        //si es un arbre.. mira el seu arbre mes proper, i mira si pot formar un quadrat
        if (map[i]=='#'){ //primer si te alguna parella a la fila (necesari per un quadrat)
            
            //cout<<"arbre a la pos global: "<<i<<" que es a la fila: "<<i/mida<<" i a la columna: "<<i%mida<<endl;

            for (int j=1; (i%mida)+j<mida; j++){ //miro desde una columna mes de la que estiguem, fins a la maxima (la que estem+j, pq sino va fora de rang)
                if (map[i+j]=='#'){ //vol dir que hem trobat una segona estrella horitzontalment (nhi pot haver mes...) (i = posicio absoluta en el vector, aixi que i%mida ens dona la fila, i li sumem j (la columna))
            
                    //cout<<"Hem trobat una parella!! a ["<<i/mida<<","<<j<<","<<map[i+j]<<"]"<<endl;

                    int fila = i/mida;
                    int col = j+(i%mida); //columna a on estava al princpi + el desplaçament
                    int despl = j; // j es el que ens hem mogut respecte la posicio inicial

                    //si hem trobat la parella, hem de "duplicar-nos enbaix..." la taula final seria:
                    //   i                         i+j
                    //
                    //   i+(mida*despl)      i+((mida+despl)*despl)
                    //  ve a ser el lloc on som + mogut despl cops abaix (mida)

                    //amb numeros per a saber quines variables utilitzar
                    // 0,0 (0)     0, 4 (4)
                    // 4,0 (20)    4, 4 (24)
                    //20 => i + (despl*mida)
                    //24 => i + ((desp*mida)+despl)

                    if((i+(despl*mida)+despl)<mida*mida && map[i+(despl*mida)]=='#' && map [i+((despl*mida)+despl)]=='#'){
                        cout<<"Hem trobat un quadrat!!"<<endl;
                        sum++;
                    }

                }
            }
        }
    }
    cout<<"Hi ha "<<sum<<" quadrats"<<endl;
}