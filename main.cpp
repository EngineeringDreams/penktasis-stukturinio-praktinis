#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>
#include <sstream>

using namespace std;

class MenuItem {
private:
    string menuItem;
    double menuPrice;

public:
    MenuItem() {
        menuItem = "";
        menuPrice = 0;
    }

    MenuItem(string name, double price) {
        menuItem = name;
        menuPrice = 0;
        setPrice(price);
    }

    string getName() const {
        return menuItem;
    }

    double getPrice() const {
        return menuPrice;
    }

    void setName(string name) {
        menuItem = name;
    }

    void setPrice(double price) {
        if (price >= 0)
            menuPrice = price;
    }
};

bool getData(MenuItem*& menuList, int& count);
void showMenu(const MenuItem* menuList, int count);
void printCheck(const MenuItem* menuList, const int* quantities, int count);
void writeCheck(ostream& out, const MenuItem* menuList, const int* quantities, int count);


int main () {
    MenuItem* menuList = nullptr;
    int count = 0;

    if (!getData(menuList, count)) {
        cout << "Meniu tuscias arba nepavyko nuskaityti failo!" << endl;
        delete[] menuList;
        return 1;
    }

    int* quantities = new int[count]();

    cout << "Sveiki atvyke i restorana \"Pavadinimas\"!" << endl;

    int pasirinkimas;
    int kiekis;

    while (true) {
        showMenu(menuList, count);
        cout << "\nPasirinkite patiekalo numeri (0 - baigti): ";

        if (!(cin >> pasirinkimas)) {
            if (cin.eof()) break;
            cout << "Klaida! Iveskite sveikaji skaiciu." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (pasirinkimas == 0)
            break;

        if (pasirinkimas < 1 || pasirinkimas > count) {
            cout << "Neteisingas patiekalo numeris! Galimas intervalas: 1-"
                 << count << "." << endl;
            continue;
        }
    }
    return 0;
}



