#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <map>
#include <sstream>
using namespace std;

void printV(vector<string> vec)
{
    for (auto v : vec)
    {
        cout << v << endl;
    }
}
int main() {
    int N{}, Q{};
    cin >> N >> Q;
    cin.ignore();
    vector<string> hrml_lines, query_lines;
    // read the hrml lines.
    for(int i = 0; i< N; i++)
    {
        string hrml_line;
        getline(cin, hrml_line);
        hrml_lines.push_back(hrml_line);
    }
    
    //read the queries.
    for (int i=0; i< Q; i++)
    {
        string query_line;
        getline(cin, query_line);
        query_lines.push_back(query_line);
    }
    
    cout << "N = " << N << " Q = " << Q << endl;
        cout << "HRML lines are" << endl;
    printV(hrml_lines);
    
    cout << "Queries are" << endl;
    printV(query_lines);
    
    map<string, string> prop_value_map;
    vector<string> tags;
    for(int i=0; i<N; i++)
    {
        string hrml_line = hrml_lines[i];
        hrml_line.erase(remove(hrml_line.begin(), hrml_line.end(),'\"'), hrml_line.end());
        hrml_line.erase(remove(hrml_line.begin(), hrml_line.end(),'>'), hrml_line.end());
        
        cout << "HRML line is: " << hrml_line << endl;
        if(hrml_line.substr(0,2) == "</")
        {
            tags.pop_back();
        }
        else 
        {
            stringstream ss;
            ss.str(""); //reset.
            ss << hrml_line;
            string tag, prop, value;
            char ch; 
            ss >> ch >> tag >> prop >> ch >> value;
            
            string temp_key = "";
            if(tags.size() > 0)
            {
                temp_key = *tags.rbegin();
                temp_key = temp_key + "." + tag;
            }
            else 
            {
                temp_key = tag;
            }
            
            tags.push_back(temp_key);
            cout << "TEMP_KEY is: " << temp_key << endl;
            prop_value_map[*tags.rbegin() + "~" + prop] = value;
     
     /*       
            while(ss)
            {
                ss >> prop >> ch >> value;
                prop_value_map[*tags.rbegin() + "~" + prop] = value;
            }
    */
        }
    }
    
    cout << "Tags are:" << endl;
    printV(tags);
    
    cout << "Prop Map is:" << endl;
    for (auto m : prop_value_map)
    {
        cout << "Prop: " << m.first << " Value: " << m.second << endl;
    }
    
    /*
    for(int i = 0; i< Q; i++)
    {
        if(prop_value_map.find(query_lines[i]) == prop_value_map.end())
            cout << "Not Found!" ;
        else 
            cout << prop_value_map[query_lines[i]] << endl;
    }
    */
    return 0;
}
