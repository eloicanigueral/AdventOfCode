#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm> //to use sort

using namespace std;

//vector<int> nums = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43, 76, 43, 78, 57, 45, 57, 76, 43, 43, 76}; //this was the example array

int main() {
    //for reading the array from a file
    ifstream f("input.txt");
    vector<int> nums;
    int x;

    while (f >> x) {
        nums.push_back(x);
    }

    map<int, int> result;

    for(int i=0; i<nums.size(); i++){
        result[nums[i]]++; //it automatically creates the key if it doesn't exist, and then we set the value to 1 (with the ++)
    }

    //to order it we need to pass in to a vector and then sort it:
    vector<pair<int, int>> v(result.begin(), result.end());
    sort(v.begin(), v.end(), [](const pair<int, int> &a, const pair<int, int> &b){
        if (a.second == b.second) return a.first < b.first;
        return a.second>b.second;
    });


    for(vector<pair<int, int>>::iterator it=v.begin(); it!=v.end(); it++){
        cout<<it->first<< " - " << it->second << endl;
    }

    cout<< "multiplicacio = " << v[0].first * v[1].first * v[2].first << endl;
}