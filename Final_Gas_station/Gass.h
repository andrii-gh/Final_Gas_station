#pragma once//Захист від подвійного включення файлу
#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;
// Структури
struct Fuel {
    string name;
    double price_per_liter;
    double liters_available;
    double liters_sold = 0;
    double money_earned = 0;
};

struct Coffee {
    string name;
    double price;
    int cups_available;
    int cups_sold = 0;
    double money_earned = 0;
};

class Gass {
private:
    vector<Fuel> fuels;
    vector<Coffee> coffees;
    double cash_f = 0;
    double cash_c = 0;
    string admin_password = "6769";

public:
    Gass();

    void wait();
    int inputI(string msg);
    double inputD(string msg);

    // Admin functions
    void admenu();
    void refillF();
    void showF();
    void changeFPrice();
    void refillC();
    void Moneytake();
    void stat();

    // User functions
    void menu();
    void buyF();
    void buyC();
    void saveToFile();   // // зберегти всі дані у файл
    void loadFromFile();
};


