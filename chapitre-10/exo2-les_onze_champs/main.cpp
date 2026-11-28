#include<iostream>
#include<string>
#include<vector>

using namespace std;

struct image{
     
};

int main(){
    int N=0;
    if (!cin>>N) {
        cout<<"RESTENT 0\n"<<"CHANGES 0\n";
        return 0;
    }
     int changes=0,restent = 0,k;
     for(k=1; k<= N ; k++){
        long long id;
        double x, y, echelle , rotation, opacite;
        int miroirX, miroirY , selectionne,largeur, hauteur;
        string chemin;
        long long octets;
        cin>> id>>x>>y>>echelle>>rotation>>opacite>>miroirX>>miroirY>>selectionne>>largeur>>hauteur>>chemin>>octets;
        if (octets==0)
        {
            cout<<"ITEM"<<k<<"SAUTE"<<"\n";
        }else {
            restent ++;
            vector<string> mod;
            if(id!=0) mod.push_back("id");
            if(selectionne==1) mod.push_back("selected");
            if(chemin!="-") mod.push_back("sourcePath");

            changes+= mod.size();
            cout<<"ITEM "<< k<<" "<<restent;
            if(mod.empty()){
                cout<< " AUCUN";
            }
            else{
                for (const auto& m: mod) cout << " "<< m;
            }
            cout<< "\n";
        }  
     }
     cout << "RESTENT"<< restent<<" \n";
     cout <<"CHANGENT"<< changes<<"\n";     
    
    return 0;
}