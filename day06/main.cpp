#include <iostream>
#include <fstream>
#include <map>
#include <set>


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



    for(map<int, set<int>>::iterator it = graella.begin(); it!=graella.end(); it++){
        cout<<it->first<<" : "<<it->second.size()<<endl;
    }



    return 0;
}