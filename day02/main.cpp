#include<iostream>
#include<string>
using namespace std;

char waypoint[6]={'r','o','y','g','b','v'};

int main() {
    string input;
    int pos=0;
    int cnt=0;
    cin>>input;
    int llegit=0;

    while(llegit<input.size()) {
        do{ //this do while is for not counting the actual position we are in....
            cout<<endl<<"Buscant la lletra: '"<<input[llegit]<<"' i ara mateix a la pos: "<<pos<<"=="<<waypoint[pos]<<endl;
            pos++;
            if (pos==6) pos=0;
            cnt++;
        } while(waypoint[pos] != input[llegit]);
        cout<<"lletra "<<input[llegit]<<" trobada al pas: "<<cnt<<endl;
        llegit++;
    }


    //---- LU QUE TENIA AL PRINCIPI.. PERO NO ACABA DE FUNCIONAR PEL pos=0... --- he fet mes facil a dalt.. ja que cada volta del while es una sola lletra
    // while(llegit<input.size()) {
    //     bool found = false;
    //     while(!found){
    //         for(int i=pos; i<6; i++){
    //             cnt+=1;
    //             cout<<endl<<"Buscant la lletra: '"<<input[llegit]<<"' i ara mateix a la pos: "<<i<<"=="<<waypoint[i]<<endl;
    //             if (waypoint[i]==input[llegit]) {
    //                 found=true;
    //                 pos=i;
    //                 break; //o continue???
    //             }
    //         }
    //         cout<<"comptador actual: "<<cnt<<endl;
    //         if (pos==6) pos=0; //torna a comencar sempre al 0.. i no es lu que hauria... nomes si ha sortit del for saps?..
    //     }
    //     llegit++;
    //     cout<<"llegits: "<<llegit<<endl;
    // }

    cout<<endl<<endl<<"Total distance is: "<<cnt<<endl;


}