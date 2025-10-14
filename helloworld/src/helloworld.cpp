#include <iostream>
#include <vector>
#include <string>
#include <bits/stdc++.h>

using namespace std;

bool checkPalindrome(string s){
    string rev_string = s;
    reverse(rev_string.begin(), rev_string.end());
    return s == rev_string;
}

int main()
{
    string input;
    cout << "Enter a string: "; 
    cin >> input;
    if (checkPalindrome(input)) {
        cout << input << " is a palindrome." << endl;
    } else {
        cout << input << " is not a palindrome." << endl;
    }
    // vector<string> msg{"Hello", "C++", "World", "from", "VS Code", "and the C++ extension"};

    // for (const string &word : msg)
    // {
    //     cout << word << " ";
    // }
    // cout << endl;

    return 0;
}
