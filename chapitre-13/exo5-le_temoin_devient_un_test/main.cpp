#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string mot;
    int w, h;
    cin >> mot >> w >> h;

    vector<vector<int>> tex(h, vector<int>(w));
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            cin >> tex[y][x];

    int k;
    cin >> k;

    int aveugles = 0, echecs = 0;

    for (int t = 0; t < k; t++) {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<int>> rendu(h, vector<int>(w));
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                cin >> rendu[y][x];

        bool fx = (flip == "X" || flip == "XY");
        bool fy = (flip == "Y" || flip == "XY");

        vector<vector<int>> attendu(h, vector<int>(w));
        bool trouve = false;
        int px = 0, py = 0, val = 0;

        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int sx = fx ? w - 1 - x : x;
                int sy = fy ? h - 1 - y : y;
                attendu[y][x] = tex[sy][sx];
                if (!trouve && attendu[y][x] != tex[y][x]) {
                    trouve = true;
                    px = x;
                    py = y;
                    val = attendu[y][x];
                }
            }
        }

        if (!trouve) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
            continue;    }

        int diff = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                if (rendu[y][x] != attendu[y][x])
                    diff++;
        if (diff == 0) {
            cout << nom << " PIXEL " << px << " " << py << " ATTENDU " << val << " OK\n";
        } else {
            cout << nom << " PIXEL " << px << " " << py << " ATTENDU " << val << " ECHEC " << diff << "\n";
            echecs++;
        }
    }
    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";
    return 0;
}