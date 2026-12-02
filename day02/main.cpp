#include<iostream>
#include<string>
using namespace std;

char waypoint[6]={'r','o','y','g','b','v'};

int main() {
    string input;
    int pos=0; //claro aixo es la pos inicial.. nohauria d comptar....
    int cnt=0;
    cin>>input;
    int llegit=0;

    while(llegit<input.size()) {
        bool found = false;
        while(!found){
            for(int i=pos; i<6; i++){
                cnt+=1;
                cout<<endl<<"Buscant la lletra: '"<<input[llegit]<<"' i ara mateix a la pos: "<<i<<"=="<<waypoint[i]<<endl;
                if (waypoint[i]==input[llegit]) {
                    found=true;
                    pos=i;
                    break; //o continue???
                }
            }
            cout<<"comptador actual: "<<cnt<<endl;
            pos=0; //torna a comencar sempre al 0.. i no es lu que hauria... nomes si ha sortit del for saps?..
        }
        llegit++;
        cout<<"llegits: "<<llegit<<endl;
    }

    cout<<"Total distance is: "<<cnt<<endl;


}