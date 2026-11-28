#include<iostream>
#include<string>
#include<vector>

using namespace std;

int main(){
    string mot;
    string n =0, c=0, a=0;
    vector<string> avant, apres_liste;
    vector<string> corige, apres;

    if(cin>> mot>> n)
    {
    for(size_t k=0; k<n; k++){
        string cle;
        if (cin>> cle) 
        avant.push_back(cle);
        
        }
    }
    if(cin>> mot>> c)
    {
        for (size_t k=0; k< c; k++){
            string cle;
            if(cin>> cle) corige.push_back(cle);
        }
    }
    if(cin>> mot>> a){
        for (size_t k=0; k<a ; ++k){
        string cle ;
        if (cin>> cle) apres_liste.push_back(cle);
        }
    }
    return 0;
}