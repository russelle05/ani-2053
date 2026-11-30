#include<iostream>
#include<string>

using namespace std;

int main(){
    string nom, mot , fautes;

    if(!(cin>> nom>> mot>> fautes)) return ;
    if(!(fautes == "SANS_SALETE" || fautes=="DEPUIS_MODIF" || fautes=="SAVED_GARDE_TEMPS" || fautes=="SAVED_GARDE_SALETE"|| fautes=="STRICT" || fautes=="ZERO_IGNORE" || fautes=="NEGATIF_COMPTE" || fautes=="SECOURS_EST_DOC" || fautes=="SECOURS_FIXE" || fautes=="SANS_NOM_VIDE") ) return;

    int temps_ecoule =0, I;
    bool change = false;
    cin>>I;
    bool Touch( bool change){change=true;}
    int Tick(int d){
        if (temps_ecoule + d > 0) temps_ecoule += d;
        if(change==vrai && temps_ecoule>=I){return true;}
        else return false;
    }
    void saved(){change = faux;
    temps_ecoule=0;}

    cout<< nom << "PASSE";
    return 0;
}