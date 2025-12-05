#include "Gass.h"

int main() {
    Gass station;// Створюємо об’єкт автозаправки

    while (true) { // Нескінченний цикл 
        cout << "\nMAIN MENU\n";
        cout << "1. Admin mode\n";
        cout << "2. User mode\n";
        cout << "3. Exit\n";

        int c;// Змінна для вибору пункту
        cout << "Select: ";
        cin >> c; // Зчитування 

        if (c == 1)
        {
            station.admenu(); // Викликаємо меню адміністратора
        }
        else if (c == 2) 
        {
            station.menu();
        }
        else if (c == 3) // Викликаємо меню ккористувача
        {
            break;// Виходимо з циклу 
        }
    }
}
