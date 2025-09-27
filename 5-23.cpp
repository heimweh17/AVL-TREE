#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <queue>
#include "avlt.h"
using namespace std;
int main(){
    string numCommands;
    getline(cin, numCommands);
    avlt tree;
    int i;
    for (i=0;i<stoi(numCommands);i++) {
        string line;
        getline(cin, line);
        istringstream iss(line);
        string s1;
        iss>>s1;
        if (s1=="insert") {
            string name;
            string id;
            getline(iss>>ws,name,'"');
            string temp;
            getline(iss>>ws,temp,'"');
            name=temp;
            iss>>id;
            tree.insert(name, id);
        }
        else if(s1== "remove") {
            int id;
            iss>>id;
            tree.remove(id);
        }
        else if (s1=="printInorder") {
            tree.printInorder();
        }
        else if (s1=="printPreorder") {
            tree.printPreorder();
        }
        else if (s1=="printPostorder") {
            tree.printPostorder();
        }
        else if (s1== "printLevelCount") {
            tree.printLevelCount();
        }
        else if(s1=="search") {
            string s2;
            iss>>s2;
            int found =s2.find('"');
            if (found!=std::string::npos){
                string s3=s2.substr(1,s2.length()-2);
                tree.search1(s3);
            }
            else{
                int id;
                id=stoi(s2);
                tree.search2(id);
            }
        }
        else if(s1=="removeInorder"){
            int n;
            iss>>n;
            tree.removeInorder(n);
        }
        else{
            cout<<"unsuccessful" << endl;
        }
    }
    return 0;
}