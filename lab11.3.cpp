#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <windows.h>
using namespace std;

void CreateTXT(char* fname)
{
    ofstream fout(fname);
    if (!fout)
    {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    char cont = 'y';
    string product, shop;
    double price;

    cin.ignore();

    while (cont == 'y' || cont == 'Y')
    {
        cout << "Введіть назву товару: ";
        getline(cin, product);

        cout << "Введіть назву магазину: ";
        getline(cin, shop);

        cout << "Введіть ціну товару (грн): ";
        while (!(cin >> price) || price < 0)
        {
            cout << "Помилка! Введіть коректну ціну: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cin.ignore();

        fout << product << ";" << shop << ";" << price << endl;

        cout << "Продовжити? (y/n): ";
        cin >> cont;
        cin.ignore();
    }
}

void AddToTXT(char* fname)
{
    ofstream fout(fname, ios::app);
    if (!fout)
    {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    char cont = 'y';
    string product, shop;
    double price;

    cin.ignore();

    while (cont == 'y' || cont == 'Y')
    {
        cout << "Введіть назву товару: ";
        getline(cin, product);

        cout << "Введіть назву магазину: ";
        getline(cin, shop);

        cout << "Введіть ціну товару (грн): ";
        while (!(cin >> price) || price < 0)
        {
            cout << "Помилка! Введіть коректну ціну: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cin.ignore();

        fout << product << ";" << shop << ";" << price << endl;

        cout << "Продовжити? (y/n): ";
        cin >> cont;
        cin.ignore();
    }
}

void PrintTXT(char* fname)
{
    ifstream fin(fname);
    if (!fin)
    {
        cout << "Файл не вдалося відкрити!\n";
        return;
    }

    string line;
    while (getline(fin, line))
    {
        cout << line << endl;
    }
}

void ShowByShop(char* fname)
{
    ifstream fin(fname);
    if (!fin)
    {
        cout << "Файл не вдалося відкрити!\n";
        return;
    }

    string target;
    cout << "Введіть назву магазину: ";
    cin.ignore();
    getline(cin, target);

    string line;
    bool found = false;

    while (getline(fin, line))
    {
        // формат: товар;магазин;ціна
        size_t p1 = line.find(';');
        size_t p2 = line.rfind(';');

        if (p1 == string::npos || p2 == string::npos) continue;

        string product = line.substr(0, p1);
        string shop = line.substr(p1 + 1, p2 - p1 - 1);
        string priceStr = line.substr(p2 + 1);
        double price = atof(priceStr.c_str());

        if (shop == target)
        {
            found = true;
            cout << "Товар: " << product << "\nЦіна: " << price << " грн\n\n";
        }
    }

    if (!found)
        cout << "Магазин не знайдений або товарів немає.\n";
}

void Menu(char* fname)
{
    int choice;

    do {
        cout << "\n======= М Е Н Ю =======\n";
        cout << "1 — Створити файл\n";
        cout << "2 — Переглянути файл\n";
        cout << "3 — Додати нові товари\n";
        cout << "4 — Показати товари за назвою магазину\n";
        cout << "0 — Вихід\n";
        cout << "Ваш вибір: ";

        while (!(cin >> choice) || choice < 0 || choice > 4)
        {
            cout << "Помилка! Введіть число 0–4: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch (choice)
        {
        case 1: CreateTXT(fname); break;
        case 2: PrintTXT(fname); break;
        case 3: AddToTXT(fname); break;
        case 4: ShowByShop(fname); break;
        }

    } while (choice != 0);
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    cout << "Введіть ім'я файлу: ";
    cin >> fname;

    Menu(fname);

    return 0;
}