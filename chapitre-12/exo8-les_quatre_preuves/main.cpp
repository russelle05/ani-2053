#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string mot, usage;
    int avant, apres, total, echecs, h, w;

    cin >> mot >> avant >> apres;
    cin >> mot >> total >> echecs;
    cin >> mot >> h >> w;

    vector<string> a(h), b(h);
    for (int i = 0; i < h; i++) cin >> a[i];
    for (int i = 0; i < h; i++) cin >> b[i];
    cin >> mot >> usage;

    int cout_s = 0, casse = 0;
    string r1 = "NON_JOUEE", r2 = "NON_JOUEE", r3 = "NON_JOUEE", r4 = "NON_JOUEE";

    cout_s += 30;
    if (apres > avant) { r1 = "ECHEC +" + to_string(apres - avant); casse = 1; }
    else r1 = "OK";

    if (!casse) {
        cout_s += 60;
        if (total == 0) { r2 = "ECHEC AUCUN_TEST"; casse = 2; }
        else if (echecs > 0) { r2 = "ECHEC " + to_string(echecs); casse = 2; }
        else r2 = "OK " + to_string(total);
    }

    if (!casse) {
        cout_s += 180;
        int diff = 0, l1 = 0, c1 = 0;
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                if (a[i][j] != b[i][j]) {
                    if (!diff) { l1 = i + 1; c1 = j + 1; }
                    diff++;
                }
            }
        }
        if (!diff) r3 = "OK";
        else { r3 = "ECHEC " + to_string(diff) + " " + to_string(l1) + " " + to_string(c1); casse = 3; }
    }

    if (!casse) {
        cout_s += 600;
        if (usage == "PLAINTE") { r4 = "ECHEC"; casse = 4; }
        else r4 = "OK";
    }

    cout << "1 COMPILATION " << r1 << "\n2 TESTS " << r2 << "\n3 CAPTURES " << r3 << "\n4 USAGE " << r4
         << "\nCOUT " << cout_s << "\n" << (casse ? "VERDICT CASSE " + to_string(casse) : "VERDICT RIEN_CASSE") << "\n";
}
