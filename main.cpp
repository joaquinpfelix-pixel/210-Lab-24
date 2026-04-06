// COMSC-210 || Lab 23 || Joaquin Felix
#include <iostream>
#include <fstream>
#include <iomanip>
#include <set>
#include "Goat.h"
using namespace std;

const int SZ_NAMES = 200;
const int SZ_COLORS = 25;
const int MAX_AGE = 20;
const int IGNORE_SIZE = 1000;

Goat select_goat(const set<Goat>& trip);
void delete_goat(set<Goat> &trip);
void add_goat(set<Goat> &trip, string [], string []);
void display_trip(const set<Goat>& trip);
int main_menu();

int main() {
    srand(time(0));
    

    // read & populate arrays for names and colors
    ifstream fin("names.txt");
    if (!fin)
    {
        cout << "ERROR: Could not open names.txt. Program will exit.\n";
        return 1;
    }

    string names[SZ_NAMES];
    int i = 0;
    
    while (i < SZ_NAMES && fin >> names[i])
    {
        i++;
    }
   
    fin.close();

    ifstream fin1("colors.txt");
    if (!fin1)
    {
        cout << "ERROR: Could not open colors.txt. Program will exit.\n";
        return 1;
    }
    
    string colors[SZ_COLORS];
    i = 0;
    while(i < SZ_COLORS && fin1 >> colors[i])
    {
        i++;
    }
    fin1.close();

    set<Goat> trip;
    int choice;

    do {
        choice = main_menu();
        switch (choice) {
            case 1:
                add_goat(trip, names, colors);
                break;
            
            case 2:
                delete_goat(trip);
                break;

            case 3:
                display_trip(trip);
                break;
            
            case 4:
                cout << "Goodbye.\n";
                break;
        }
    } while (choice != 4);

    return 0;
}

int main_menu() 
{
    int choice;

    cout << "\n*** GOAT MANAGER 3001 ***\n";
    cout << "[1] Add a goat\n";
    cout << "[2] Delete a goat\n";
    cout << "[3] List goats\n";
    cout << "[4] Quit\n";
    
    cin >> choice;

    while (cin.fail() || choice < 1 || choice > 4)
    {
        cin.clear();
        cin.ignore(IGNORE_SIZE, '\n');
        cout << "ERROR: Enter 1-4: ";
        cin >> choice;
    }

    return choice;
}

void add_goat(set<Goat> &trip,
              string names[], string colors[])
{
    int randName = rand() % SZ_NAMES;
    int randColor = rand() % SZ_COLORS;
    int age = rand() % (MAX_AGE + 1);

    Goat g(names[randName], age, colors[randColor]);

    auto result = trip.insert(g);

    if (result.second)
    {
        cout << "Goat added.\n";
    
    }
    else
    {
        cout << "Duplicate Goat not added.\n";
    }
}

Goat select_goat(const set<Goat>& trip)
{
    int index = 1;

    for (const Goat& g : trip)
    {
        cout << "[" << index << "] "
             << g.get_name() << " ("
             << g.get_age() << ", "
             << g.get_color() << ")\n";
        index++;
    }

    int choice;
    cout << "Select goat: ";
    cin >> choice;

    while (cin.fail() || choice < 1 || choice >= index)
    {
        cin.clear();
        cin.ignore(IGNORE_SIZE, '\n');
        cout << "ERROR: Invalid choice: ";
        cin >> choice;
    }

    index = 1;
    for (const Goat& g: trip)
    {
        if (index == choice)
        {
            return g;
        }

        index++;
    }
    
    return Goat();
}

void delete_goat(set<Goat> &trip)
{
    if (trip.empty())
    {
        cout << "No goats to delete.\n";
        return;
    }

    Goat g = select_goat(trip);
    trip.erase(g);

    cout << "Goat deleted.\n";
}

void display_trip(const set<Goat>& trip)
{
    if (trip.empty())
    {
        cout << "No goats in the set.\n";
        return;
    }

    cout << left << setw(5) << "No."
         << setw(15) << "Name"
         << setw(6) << "Age"
         << setw(10) << "Color" << "\n";
    cout << string(36, '-') << "\n";

    int index = 1;

    for (const Goat& g : trip)
    {
        cout << left
             << setw(5) << index
             << setw(15) << g.get_name()
             << setw(6) << g.get_age()
             << setw(10) << g.get_color() << "\n";
        index++;
    }
    cout << "\nTotal goats: " << trip.size() << "\n\n";
}