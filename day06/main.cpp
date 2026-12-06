#include <iostream>
#include <fstream>
#include <map>

using namespace std;

map<int, int> graella;

int main(){
    ifstream f("input.txt");
    string linia;

    while(f>>linia){
        int primer=linia[0]-'0'; //el -'0' es per passar de char a int... vale clar pero aixo fallara amb ints > 9... suposo q he d fer un find o algo...
        int i=1;
        while(i<linia.size()){
            if(linia[i]=='-' || linia[i]==','){
                i++;
            }
            graella[primer]++;
            graella[linia[i]-'0']++;
            i++;
        }
    }

    for(map<int,int>::iterator it = graella.begin(); it!=graella.end(); it++){
        cout<<it->first<<" : "<<it->second<<endl;
    }



    return 0;
}