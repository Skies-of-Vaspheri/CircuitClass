
#include <iostream>
#define TEMPL_CANT_SEP
#include "InErr.hpp"
#include "linkedList.hpp"
#include "circuitSeries.hpp"
#include "circuitParallel.hpp"

using namespace std;

int main() {
    bool exit = false;
    unsigned short menu, submenu, secondaryVal;
    LinkedList<Circuit*> list;

    cout << "Hello! Welcome to the Circuit Builder Program\n";

    do {
        cout << "\n\tMenu:\n"
        "1) Make A Circuit Node\n"
        "2) Add An Element to a Set\n"
        "3) Change a Value\n"
        "4) Print a Node\n"
        "5) Print All\n"
        "6) Exit\n";
        cin >> menu;
        cin.ignore(INF_STREAM, '\n');
        switch (menu) {
            case 1: {
                cout << "\n\tSubmenu:\n"
                "0) Back\n"
                "1) Resistor\n"
                "2) Series\n"
                "3) Parallel\n";
                cin >> submenu;
                cin.ignore(INF_STREAM, '\n');
                switch (submenu) {
                    case 1: {
                        double res, volt;
                        cout << "Enter Resistance:\n";
                        cin >> res;
                        cout << "Enter Voltage:\n";
                        cin >> volt;
                        list += new Circuit(res,volt);
                        cout << "Circuit Made!\n";
                    } break;
                    case 2: {
                        list += new Series();
                        cout << "Series Made!\n";
                    } break;
                    case 3: {
                        list += new Parallel();
                        cout << "Parallel Made!\n";
                    } break;
                }
            } break;
            case 2: {
                cout << "Enter the index of the item you want to move:\n";
                cin >> submenu;
                if (submenu < list.getCount()) {
                    cout << "Enter the index of the series or parallel:\n";
                    cin >> secondaryVal;
                    if (secondaryVal < list.getCount()) {
                        (*list[secondaryVal]) += list[submenu];
                    }
                    else {
                        cout << "Error :(\n";
                    }
                }
                else {
                    cout << "Out of bounds :(\n";
                }
            } break;
            case 3: {
                cout << "Enter the index of the part you want to edit:\n";
                cin >> submenu;
                cout << "1) Resistance\n"
                    "2) Voltage\n";
                cin >> secondaryVal;
                if (secondaryVal == 1) {
                    cout << "New Resistance:\n";
                    cin >> secondaryVal;
                    list[submenu] ->setRes(secondaryVal);
                    cout << "It is done\n";
                } else if (secondaryVal == 2) {
                    cout << "New Voltage:\n";
                    cin >> secondaryVal;
                    list[submenu] ->setVolt(secondaryVal);
                    cout << "It is done\n";
                }
            } break;
            case 4: {
                cout << "Enter the index of the item you want to print:\n";
                cin >> submenu;
                if (submenu < list.getCount()) {
                    list[submenu] -> print(cout);
                }
                else {
                    cout << "Out of bounds :(\n";
                }
            } break;
            case 5: {
                for (size_t i = 0; i < list.getCount();i++) {
                    cout << i << ") ";
                    list[i] -> print(cout);
                    cout << "\n";
                }
            } break;
            case 6: {
                exit = true;
            } break;
        }

    } while (!exit);

    cout << "Press the Any Key to exit\n";
    cin.get();
    return 0;
}
