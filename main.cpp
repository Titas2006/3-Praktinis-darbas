#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};
// ======= Faila atidarymas ir nuskaitymas
void getData(menuItemType menuList[], int &count) {
    ifstream inFile("../menu.txt");

    if (!inFile) {
        cout << "Nepavyko atidaryti menu.txt failo!\n";
        exit(1);
    }

    count = 0;
    while (inFile >> menuList[count].menuItem >> menuList[count].menuPrice) {
        count++;
    }

    inFile.close();
}

void showMenu(menuItemType menuList[], int count) {
    cout << "===== MENIU =====\n";

    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". "
             << menuList[i].menuItem << " - "
             << fixed << setprecision(2)
             << menuList[i].menuPrice << " EUR\n";
    }

    cout << "\nPasirinkite patiekala (0 - baigti):\n";
}
// =======Saskaitos isvedimas ==============
void printCheck(menuItemType menuList[], int pasirinkimai[], int kiekiai[], int n) {
    ofstream outFile("../receipt.txt");

    if (!outFile) {
        cout << "Nepavyko sukurti receipt.txt failo!\n";
        return;
    }

    double suma = 0;

    cout << "\n===== SASKAITA =====\n";
    outFile << "===== SASKAITA =====\n";

    for (int i = 0; i < n; i++) {
        int idx = pasirinkimai[i];
        double kaina = menuList[idx].menuPrice * kiekiai[i];
        suma += kaina;

        cout  << kiekiai[i] << " " << menuList[idx].menuItem << "  "
              << fixed << setprecision(2) << kaina << " EUR\n";

        outFile << kiekiai[i] << " " << menuList[idx].menuItem << "  "
                << fixed << setprecision(2) << kaina << " EUR\n"; // <-- pridetas formatavimas
    }

    double pvm = suma * 0.21;
    double galutine = suma + pvm;

    cout    << "\nPVM (21%):      " << fixed << setprecision(2) << pvm      << " EUR\n";
    cout    << "Galutine suma:  " << fixed << setprecision(2) << galutine << " EUR\n";

    outFile << "\nPVM (21%):      " << fixed << setprecision(2) << pvm      << " EUR\n"; // <-- pridetas formatavimas
    outFile << "Galutine suma:  " << fixed << setprecision(2) << galutine << " EUR\n"; // <-- pridetas formatavimas

    outFile.close();
    cout << "\nSaskaita issaugota\n";
}

int main() {
    menuItemType menuList[50];
    int count;

    getData(menuList, count);
    showMenu(menuList, count);

    int pasirinkimai[50];
    int kiekiai[50];
    int n = 0;

    int pasirinkimas;

    while (true) {
        cin >> pasirinkimas;

        if (pasirinkimas == 0)
            break;

        if (pasirinkimas < 1 || pasirinkimas > count) {
            cout << "Blogas pasirinkimas!\n";
            continue;
        }

        int kiekis;
        cout << "Patiekalo kiekis: ";
        cin >> kiekis;

        pasirinkimai[n] = pasirinkimas - 1;
        kiekiai[n] = kiekis;
        n++;
    }

    printCheck(menuList, pasirinkimai, kiekiai, n);

    return 0;
}