#include<iostream>
#include<string>
#include<vector>

using namespace std;

int main(){
    int S,V,F;

    if(!cin>> S>> V>> F)
    return 0;
   
    int N;
    if(!cin>>N) return 0;
    vector<string> type(N);
    vector<int> index_suppr(N, 0);
    for (int i =0; i< N; i++){
        cin>> type[i];
        if (type[i]== " SUPRIME"){
            cin>> index_suppr[i];
        }
    }
    int total_creees =0;
    vector<int> tableau;
    vector<int> nombre_de_liberation;
    auto liberer_texture = [&](int tex_id, const string& k_str){
        nombre_de_liberation[tex_id - 1]++;
        if(nombre_de_liberation[tex_id-1]>1){
            cout<<"PLANTAGE "<< k_str<<" TEXTURE"<<tex_id<<"\n";
            exit(0);
        }
    };
     for (int i = 0; i<N; ++i){
        string t = type[i];
        int k= i+1;
        if(t== "AJOUTE"){
            total_creees++;
            nombre_de_liberation.push_back(0);
            tableau.push_back(total_creees);
           } 
           else if(t=="SUPPRIME"){
                int idx = index_suppr[i];
                int tex_id = tableau[idx];
                for (int s =0 ; s<S; ++s){
                    liberer_texture(tex_id, to_string(k));
                }
                tableau.erase(tableau.begin() + idx);
            }
            else if ( t== "VIDE")
            {
                for (int tex_id: tableau){
                    for (int v=0; v<V; ++v){
                      liberer_texture(tex_id, to_string(k));
                    }
                }
                tableau.clear();
            }
        }
        for( int tex_id: tableau){
            for(int f_cnt =0; f_cnt<F; ++f_cnt){
                liberer_texture(tex_id, "FIN");
            }
        }
        int fuite=0;
        vector<int> perdues;
        for (int i=0; i<total_creees; ++i){
            fuite++;
            perdues.push_back(i+1);
        }
        cout<< "CREEES" << total_creees <<"\n";
        cout<< "FUITES" <<fuite<<"\n";
        cout<<"PERDUES";
        if(perdues.empty()){
            cout<<" AUCUN"<<"\n";
        }else{
            for(int p: perdues){
                cout<<" " <<p;
            }
            cout<< "\n";
        }
     


    return 0;
}