#include <bits/stdc++.h>
using namespace std;

void printVec(const vector<int>& v)
{
    for (auto i: v)
        cout << i << " ";
    cout << endl;
}

int main() {
    vector<int> v = {1, 2, 3, 4, 3, 5};

    cout << "Original vector:" << endl;
    printVec(v);  
   
     // Remove all occurrences of 3 from vector v
    auto ne = remove(v.begin(), v.end(), 3);
    cout << "Vector after remove:" << endl;
    printVec(v);  

  	v.erase(ne, v.end());
    cout << "Vector after erase:" << endl;

    printVec(v);  
    return 0;
}