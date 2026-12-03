#include <iostream>
#include <string>
#include <vector>

using namespace std;
vector<string> map;

int main() {
    string line;
    cin>>line;
    while (line != "!"){
        map.push_back(line);
        cin>>line;
    };

    int sum=0;

    for (int i=0; i<map.size(); i++){
        cout<<map[i]<<endl;
        for (int j=i; j<map.size(); j++){
            //per mirar horitzontalment si te un "gemelo" a x distancia, ii desprs he de mirar si enbaix a la mateixa distancia tb hi ha
            //a baix seria una cosa com (hauria d saber la mida horitzontal i verttical de la "matriu", com q es un quadrat aliugal dividint la size entre 2 i es lu mateix no??)
            //a lu q anava, seria (n + dist)*dist (el quadrat seria:)
            // n             n+dist
            //n*dist         (n+dist)*dist

            //iiii j seria la dist

            //per tant a on trobi un arbre a distancia j pues mirar tot lu altre... claro seria un if aqui ja.. i si passa totes les proves pues +1, sino break.
        }
    }
    cout<<"Hi ha "<<sum<<" quadrats"<<endl;
}