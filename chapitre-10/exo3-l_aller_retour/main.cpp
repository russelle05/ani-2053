#include <iostream>
#include <string>
#include <iomanip> 

using namespace std;

int main() {
    double w, h, cx = 0, cy = 0, zoom = 1;
    if (!(cin >> w >> h)) return 0;
    string cmd;
    while (cin >> cmd) {
        if (cmd == "VERS_MONDE" || cmd == "PIXEL" || cmd == "VERS_PIXEL") {
            double a, b;
            cin >> a >> b;
            if (cmd == "VERS_MONDE") {
                cout << fixed << setprecision(2) << "MONDE " 
                     << (cx + (a - w / 2) / zoom) << " " 
                     << (cy + (b - h / 2) / zoom) << "\n";
            } else {
                cout << fixed << setprecision(2) << "PIXEL " 
                     << ((a - cx) * zoom + w / 2) << " " 
                     << ((b - cy) * zoom + h / 2) << "\n";
            }
        }
        else if (cmd == "DEPLACE") {
            double dx, dy; 
            cin >> dx >> dy;
            cx -= dx / zoom; 
            cy -= dy / zoom;
        }
        else if (cmd == "ZOOM") {
            double f, px, py; 
            cin >> f >> px >> py;
            double ax = cx + (px - w / 2) / zoom;
            double ay = cy + (py - h / 2) / zoom;
            zoom = max(0.02, min(64.0, zoom * f));
            cx = ax - (px - w / 2) / zoom; 
            cy = ay - (py - h / 2) / zoom;
        }
        else if (cmd == "GRILLE") {
            double m, s = 1; 
            cin >> m;
            while (s * zoom < m) s *= 2;
            while (s * 0.5 * zoom >= m) s *= 0.5;
            cout << fixed << setprecision(6) << "GRILLE " << s << "\n";
        }
        else if (cmd == "ORIGINE") {
            cx = 0; 
            cy = 0; 
            zoom = 1;
        }
    }
    cout << fixed << setprecision(2) << "CENTRE " << cx << " " << cy << "\n"
         << "ZOOM " << zoom << "\n";
         
    return 0;
}