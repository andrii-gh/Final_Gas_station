#include "Gass.h"

Gass::Gass() {
    loadFromFile();

    if (fuels.empty()) {
        fuels = {
            {"A-95", 55, 500},
            {"A-92", 52, 400},
            {"Diesel", 50, 600}
        };

        coffees = {
            {"Americano", 25, 100},
            {"Cappuccino", 30, 80},
            {"Latte", 32, 70}
        };

        saveToFile();
    }
}

void Gass::wait() {
    cout << "\nPress Enter...";
    cin.ignore();
    cin.get();
}

int Gass::inputI(string msg) {
    int x;
    cout << msg;
    cin >> x;
    return x;
}

double Gass::inputD(string msg) {
    double x;
    cout << msg;
    cin >> x;
    return x;
}

void Gass::admenu() {
    string pass;
    cout << "Enter admin password: ";
    cin >> pass;

    if (pass != admin_password) {
        cout << "wrong pass";
        return;
    }

    while (true) {
        cout << "Admin menu\n";
        cout << "1. Refill fuel\n";
        cout << "2. Show fuel availability\n";
        cout << "3. Change fuel price\n";
        cout << "4. Refill coffee machine\n";
        cout << "5. Withdraw cash\n";
        cout << "6. Show statistics\n";
        cout << "7. Exit\n";

        int c = inputI("Select option: ");

        if (c == 1) refillF();
        else if (c == 2) showF();
        else if (c == 3) changeFPrice();
        else if (c == 4) refillC();
        else if (c == 5) Moneytake();
        else if (c == 6) stat();
        else if (c == 7) break;
    }
}

void Gass::refillF() {
    cout << "Refilling fuel\n";
    for (int i = 0; i < fuels.size(); i++)
    {
        cout << i << ". " << fuels[i].name << " (" << fuels[i].liters_available << " L)\n";
    }

    int type = inputI("Choose fuel type: ");
    double liters = inputD("Enter liters to add: ");

    fuels[type].liters_available += liters;

    saveToFile();
    cout << "Fuel refilled!\n";
}

void Gass::showF() {
    cout << "Stocking fuel\n";
    for (auto& f : fuels)
    {
        cout << f.name << ": " << f.liters_available << " L\n";
    }
}

void Gass::changeFPrice() {
    cout << "Fuel price\n";
    for (int i = 0; i < fuels.size(); i++)
    {
        cout << i << ". " << fuels[i].name << ": " << fuels[i].price_per_liter << " UAH/l\n";
    }

    int type = inputI("Choose fuel type: ");
    double price = inputD("Enter new price: ");

    fuels[type].price_per_liter = price;

    saveToFile();
    cout << "Price changed succesfuly\n";
}

void Gass::refillC() {
    cout << "Coffe\n";
    for (int i = 0; i < coffees.size(); i++)
    {
        cout << i << ". " << coffees[i].name << " (" << coffees[i].cups_available << " cups)\n";
    }

    int type = inputI("Choose coffee type: ");
    int cups = inputI("Enter cups to add: ");

    coffees[type].cups_available += cups;

    saveToFile();
    cout << "Coffee refilled!\n";
}

void Gass::Moneytake() {
    cout << "\nFuel cash: " << cash_f << " UAH\n";
    cout << "Coffee cash: " << cash_c << " UAH\n";

    cash_f = cash_c = 0;

    saveToFile();
    cout << "U took all cash";
}

void Gass::stat() {
    cout << "Sales";

    cout << "\nFuel:\n";
    for (auto& f : fuels)
    {
        cout << f.name << ": sold " << f.liters_sold << " L, earned " << f.money_earned << " UAH\n";
    }

    cout << "\nCoffee:\n";
    for (auto& c : coffees)
    {
        cout << c.name << ": sold " << c.cups_sold << " cups, earned " << c.money_earned << " UAH\n";
    }
}

void Gass::menu() {
    while (true) {
        cout << "Menu\n";
        cout << "1. Buy fuel\n";
        cout << "2. Buy coffee\n";
        cout << "3. Exit\n";

        int c = inputI("Choose option: ");

        if (c == 1) buyF();
        else if (c == 2) buyC();
        else if (c == 3) break;
    }
}

void Gass::buyF() {
    cout << "Buy fuel\n";
    for (int i = 0; i < fuels.size(); i++)
        cout << i << ". " << fuels[i].name << " - " << fuels[i].price_per_liter << " UAH/L\n";

    int type = inputI("Select fuel type: ");
    cout << "1. By liters\n2. By money\n";

    int mode = inputI("Select mode: ");

    if (mode == 1) {
        double l = inputD("Enter liters: ");
        if (l > fuels[type].liters_available) {
            cout << "Not enough fuel\n";
            return;
        }
        double cost = l * fuels[type].price_per_liter;
        fuels[type].liters_available -= l;
        fuels[type].liters_sold += l;
        fuels[type].money_earned += cost;
        cash_f += cost;

        saveToFile();
        cout << "Fuel purchased: " << l << " L for " << cost << " UAH\n";
    }
    else {
        double money = inputD("Enter money: ");
        double liters = money / fuels[type].price_per_liter;

        if (liters > fuels[type].liters_available) {
            cout << "Not enough fuel!\n";
            return;
        }

        fuels[type].liters_available -= liters;
        fuels[type].liters_sold += liters;
        fuels[type].money_earned += money;
        cash_f += money;

        saveToFile();
        cout << "Purchased " << liters << " L for " << money << " UAH\n";
    }
}

void Gass::buyC() {
    cout << "Coffe shop\n";
    for (int i = 0; i < coffees.size(); i++)
        cout << i << ". " << coffees[i].name << " - " << coffees[i].price << " UAH\n";

    int type = inputI("Select type: ");

    if (coffees[type].cups_available <= 0) {
        cout << "No free cups\n";
        return;
    }

    coffees[type].cups_available--;
    coffees[type].cups_sold++;
    coffees[type].money_earned += coffees[type].price;
    cash_c += coffees[type].price;

    saveToFile();
    cout << "U bought coffe";
}

void Gass::saveToFile() {
    ofstream f("gas_data.txt");

    // fuel count
    f << fuels.size() << "\n";
    for (auto& x : fuels) {
        f << x.name << "\n"<< x.price_per_liter << "\n"<< x.liters_available << "\n"<< x.liters_sold << "\n"<< x.money_earned << "\n";
    }

    // coffee count
    f << coffees.size() << "\n";
    for (auto& c : coffees) {
        f << c.name << "\n"<< c.price << "\n"<< c.cups_available << "\n"<< c.cups_sold << "\n"<< c.money_earned << "\n";
    }

    // money
    f << cash_f << "\n";
    f << cash_c << "\n";

    f.close();
}

void Gass::loadFromFile() {
    ifstream f("gas_data.txt");
    if (!f.is_open())
    {
        return;
    }

    fuels.clear();
    coffees.clear();

    int count;

    f >> count;
    f.ignore();

    for (int i = 0; i < count; i++) {
        Fuel x;
        getline(f, x.name);
        f >> x.price_per_liter;
        f >> x.liters_available;
        f >> x.liters_sold;
        f >> x.money_earned;
        f.ignore();
        fuels.push_back(x);
    }

    f >> count;
    f.ignore();

    for (int i = 0; i < count; i++) {
        Coffee c;
        getline(f, c.name);
        f >> c.price;
        f >> c.cups_available;
        f >> c.cups_sold;
        f >> c.money_earned;
        f.ignore();
        coffees.push_back(c);
    }

    f >> cash_f;
    f >> cash_c;

    f.close();
}