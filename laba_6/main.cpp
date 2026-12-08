#include "queries.h"
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    PGconn* db = PQconnectdb("");
    if (PQstatus(db) != CONNECTION_OK)
    {
        cout << PQerrorMessage(db);
        PQfinish(db);
        return 1;
    }

    int cmd = -1;
    while (cmd != 0)
    {
        cout << "\n1. Показать товары\n";
        cout << "2. Показать категории\n";
        cout << "3. Посчитать стоимость товаров в магазине\n";
        cout << "4. Добавить категорию\n";
        cout << "5. Добавить количество товара в магазин\n";
        cout << "6. Продать товар\n";
        cout << "7. Создать товар\n";
        cout << "8. Изменить товар\n";
        cout << "9. Показать историю цен\n";
        cout << "10. Удалить пустую категорию\n";
        cout << "11. Удалить товар\n";
        cout << "12. Переименовать категорию\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        string vvod;
        if (!getline(cin, vvod)) break;
        if (vvod.empty() || vvod.size() > 2 || vvod.find_first_not_of("0123456789") != string::npos)
        {
            cout << "Введите число от 0 до 12.\n";
            continue;
        }
        cmd = atoi(vvod.c_str());

        switch (cmd)
        {
            case 1: pokazatTovary(db); break;
            case 2: pokazatKategorii(db); break;
            case 3: poschitatStoimost(db); break;
            case 4: dobavitKategoriyu(db); break;
            case 5: dobavitVMagazin(db); break;
            case 6: prodatTovar(db); break;
            case 7: sozdatTovar(db); break;
            case 8: izmenitTovar(db); break;
            case 9: pokazatIstoriyuTsen(db); break;
            case 10: udalitKategoriyu(db); break;
            case 11: udalitTovar(db); break;
            case 12: pereimenovatKategoriyu(db); break;
            case 0: break;
            default: cout << "Введите число от 0 до 12.\n";
        }
    }

    PQfinish(db);
    return 0;
}
