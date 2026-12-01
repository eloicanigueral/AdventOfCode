#include <iostream>
#include <vector>
#include <map>

using namespace std;

vector<int> nums = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43, 76, 43, 78, 57, 45, 57, 76, 43, 43, 76};

int main() {
    map<int, int> result;

    for(int i=0; i<nums.size(); i++){
        result[nums[i]]++; //it automatically creates the key if it doesn't exist, and then we set the value to 1 (with the ++)
        cout<<"llegit"<<endl;
    }

    //order here

    for(map<int, int>::iterator it=result.begin(); it!=result.end(); it++){
        cout<<it->first<< " - " << it->second << endl;
    }

    //cout<< "multiplicacio = " << result[0]->first * result[1]->first * result[2]->first << endl;
}