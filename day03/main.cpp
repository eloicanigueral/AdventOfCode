#include <iostream>
#include <string>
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

    for (int i=0; i<map.size(); i++){ //passa per tots els elements de la llista
        //si es un arbre.. mira el seu arbre mes proper, i mira si pot formar un quadrat
        if (map[i]=='#'){
            for (int j=(i%mida)+1; (i%mida)+j<mida; j++){ //miro desde la columna q estem, fins a la maxima (mida) //---------------- o aquest ooo el de lif de abaix ha de ser /....vale lu de el mig es pq m feia un (fora de rang nose com es diu en angles.. ara maxim vaig a la olumna maxima...).. a i jo m pesnsava que ++j (sumar abans).. es com fer un (i%mida)+1 ...
                if (map[i+j]=='#'){ //vol dir que hem trobat una segona estrella horitzontalment (nhi pot haver mes...) (i = posicio absoluta en el vdecotr, aixi que i%mida ens dona la fila, i li sumem j (la columna))
                    cout<<"N'hem trobat una!! a ["<<i/mida<<","<<j<<","<<map[i+j]<<"]"<<endl;
                    sum++;
                }
                //per mirar horitzontalment si te un "gemelo" a x distancia, ii desprs he de mirar si enbaix a la mateixa distancia tb hi ha
                //a baix seria una cosa com (hauria d saber la mida horitzontal i verttical de la "matriu", com q es un quadrat aliugal dividint la size entre 2 i es lu mateix no??)
                //a lu q anava, seria (n + dist)*dist (el quadrat seria:)
                // n             n+dist
                //n*dist         (n+dist)*dist
    
                //iiii j seria la dist
    
                //per tant a on trobi un arbre a distancia j pues mirar tot lu altre... claro seria un if aqui ja.. i si passa totes les proves pues +1, sino break.
              //  if(map[j]){}
            }
        }
        //si no estem en un arbre, no fa res
    }

///----------------- nomes seveix o el d dalt o aquest d baix (amb /mida...)
    // for (int i=0; i<map.size()/mida; i++){ //row
    //     for (int j=0; j<map.size()/mida; j++){ //columns
    //         //per mirar horitzontalment si te un "gemelo" a x distancia, ii desprs he de mirar si enbaix a la mateixa distancia tb hi ha
    //         //a baix seria una cosa com (hauria d saber la mida horitzontal i verttical de la "matriu", com q es un quadrat aliugal dividint la size entre 2 i es lu mateix no??)
    //         //a lu q anava, seria (n + dist)*dist (el quadrat seria:)
    //         // n             n+dist
    //         //n*dist         (n+dist)*dist

    //         //iiii j seria la dist

    //         //per tant a on trobi un arbre a distancia j pues mirar tot lu altre... claro seria un if aqui ja.. i si passa totes les proves pues +1, sino break.
    //         if(map[j]){}
    //     }
    // }
    cout<<"Hi ha "<<sum<<" quadrats"<<endl;
}