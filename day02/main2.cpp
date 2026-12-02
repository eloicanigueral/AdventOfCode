#include<iostream>
#include<string>
#include<map>
using namespace std;

char waypoint[6]={'r','o','y','g','b','v'};
//this sould be an "inneficient" way to make the robot move the further it can (so if we are in a r position, we want to move the further (r again), or v... b... g... in this order, from further to closer)
int main() {
    string input;
    int pos=0;
    int cnt=0;
    cin>>input;
    int llegit=0;

    //we always start on an r position.. so first what we want is to order the array repeating as many a we can the actual letter:
    map<char,int> ordered;
    for (int i=0; i<input.size(); i++){
        ordered[input[i]]++;
    }

    while(llegit<input.size()) {

        //first we have to look for the furthest letter:
        for (int j=6; j>0; j--){ //starting from the maximum distance (6) and decrementing
            char c = waypoint[(pos+j)%6]; //first if we can we have to look for the same we are in + distance || %6 for not passing the array size

            cout<<endl<<"Buscant la lletra: '"<<c<<"' i ara mateix a la pos: "<<(pos+j)%6<<"=="<<waypoint[(pos+j)%6]<<endl;
            
            if (ordered[c]>0) {
                ordered[c]--;
                cnt+=j;
                pos = (pos+j)%6; //we have to update the position we are on.
                cout<<"lletra "<<c<<" trobada al pas: "<<cnt<<endl;
                break;
            }
        }
        llegit++;
    }


    cout<<endl<<endl<<"Total distance is: "<<cnt<<endl;
}