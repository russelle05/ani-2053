#include<iostream>
#include<string>
#include<vector>

using namespace std;
 int main(){
    vector<vector<string>> blocs(1);
    vector<string> dep_a, dep_b;
    vector<string> nom_objet;
    vector<bool> detruits;

    auto obtenir_index =[&](const string& x){
        for (size_t i=0; i< nom_objet.size(); i++){
            if (nom_objet[i]==x)
            return(int)i;}
            nom_objet.push_back(x);
            detruits.push_back(false);
            return (int)nom_objet.size() - 1;
        };
        auto detruire = [&](const string& x, bool explicite){
            int idx = obtenir_index(x);
            if(detruits[idx])
            return;
            for (size_t i=0; i< dep_a.size(); ++i){
                if(dep_a[i]==x){
                    int b_idx = obtenir_index(dep_b[i]);
                    if(detruits[b_idx]){
                        cout<< "PLANTAGE "<< dep_a[i]<<" "<< dep_b[i]<<"\n";
                        exit(0);
                    }
                }
            }
            detruits[idx]=true;
            if (explicite)
            cout <<"FERME " << x <<"\n";
            else cout <<"DETRUIT "<< x<<"\n";
    };
    string type, a , b;
    while (cin>>type){
        if (type=="DECL"){
            cin>>a;
            obtenir_index(a);
            blocs.back().push_back(a);
        }
        else if (type=="DEPEND"){
            cin>> a>>b;
            dep_a.push_back(a);
            dep_b.push_back(b);
        }
        else if (type == "{"){
            blocs.push_back({});
        }
        else if (type=="}")
        {
            if(!blocs.empty())
            {
           vector<string> bloc_courant = blocs.back();
           blocs.pop_back();
           for (int i = (int)bloc_courant.size() - 1; i >=0; --i)
           {
            detruire(bloc_courant[i], false);
           }
         }
        }
        else if (type=="FERME")
        {
            cin>>a;
            detruire(a, true);
        }
    }
    while (!blocs.empty())
    {
        vector<string>bloc_courant = blocs.back();
        blocs.pop_back();
        for (int i = (int)bloc_courant.size() - 1 ; i >=0; --i)
        {
            detruire(bloc_courant[i], false);
        }
    }
    cout<<"PROPRE"<<"\n";
    return 0;
    

 } 
 