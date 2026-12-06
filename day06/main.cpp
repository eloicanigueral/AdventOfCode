#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <vector>


using namespace std;

map<int, set<int>> graella; //el set es per tenir una llista dels veins que te... (set pq es sense repetits i ordenat...)

int main(){
    ifstream f("input.txt");
    string linia;

    while(getline(f, linia)){ //uff el putugetline recordarlooo!!!!...
        int nums = linia.find('-');
        int primer=stoi(linia.substr(0, nums)); //comencant desde la pos 0.. treiem a partir de la posicio nums... i amb stoi ho passo a int 

        int i=nums+1; //posicio despres de -
        while(i<linia.size()){
            if(linia[i]==',') i++;

            nums = linia.find(',', i); //perque busqui des de i...
            if (nums == string::npos) nums=linia.size(); //si eno ens ha tornat cap posicio (pq ja no hi ha mes comes...)

            int vei = stoi(linia.substr(i,nums-i));
            graella[primer].insert(vei);
            graella[vei].insert(primer);

            i=nums;
        }
    }

    //aqui un for i els q tenen grau  <4.. borrarlos...
    while(graella.size()>1){
        vector<int> borrar; //elements a borrar...

        for(map<int, set<int>>::iterator it = graella.begin(); it!=graella.end(); it++){
            if(it->second.size()<4) borrar.push_back(it->first); //borrar totes les vores (els q no tenen grau 4...)
        }

        //treure de cada "node" els vertexs borrats, i aixi disminueixen tb el grau
        for(int i=0; i<borrar.size(); i++){ //per cada element a borrar...
            int n = borrar[i]; //numero/vertex/node a borrar

            for(set<int>::iterator it=graella[n].begin(); it!=graella[n].end(); it++){ //agafant els seus veins... li treiem
                graella[*it].erase(n); //it és l'iterador (que recorrer els veins (el set) de n (numero a eliminar))
                //per tant *it el valor/node al qual hem de restar un"grau"
                //aixi que busquem graella[vei_de_n] i esborrem la n del seu set
            }
            graella.erase(n); //borar l'element de la graella...
        }
    }


        cout<<graella.begin()->first<<endl;



    return 0;
}