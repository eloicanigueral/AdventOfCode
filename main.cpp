#include <iostream>
#include <string>
#include <map>

using namespace std;

int list[] = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43, 76, 43, 78, 57, 45, 57, 76, 43, 43, 76};

int main() {
    map<int, int> result;

    for(int i=0; i<list.size(), i++){
        for(map<int, int>::iterator it=result.begin(); it!=result.end(); it++){
            if(it->first == list[i]){
                it->second++
            } else {

                result.insert(make_pair(list[i], 1));
            }
        }
        cout<<"llegit"<<endl;
    }

    //order here

    for(map<int, int>::iterator it=result.begin(); it!=result.end(); it++){
        cout<<it->first<<endl;
    }

    cout<< "multiplicacio = " << result[0]->first * result[1]->first * result[2]->first << endl;
}