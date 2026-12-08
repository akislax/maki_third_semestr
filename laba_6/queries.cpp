#include "queries.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static string vvesti(const char* podskazka)
{
    cout << podskazka;
    string vvod;
    getline(cin, vvod);
    auto nachalo = vvod.find_first_not_of(" \t\r");
    if (nachalo == string::npos) return "";
    return vvod.substr(nachalo, vvod.find_last_not_of(" \t\r") - nachalo + 1);
}

static bool polozhitelnoeChislo(const string& vvod)
{
    return vvod.find_first_not_of("0123456789") == string::npos &&
           vvod.find_first_not_of('0') != string::npos;
}

static bool proveritTsenu(string& tsena)
{
    if (tsena.empty()) return false;
    auto tochka = tsena.find_first_not_of("0123456789");
    if (tochka == string::npos) return true;
    if (tochka == 0 || (tsena[tochka] != '.' && tsena[tochka] != ',')) return false;
    string drob = tsena.substr(tochka + 1);
    if (drob.empty() || drob.size() > 2 || drob.find_first_not_of("0123456789") != string::npos) return false;

    tsena[tochka] = '.';
    return true;
}

static void vypolnitZapros(PGconn* db, const string& sql, const vector<string>& parametry, const string& pustoyOtvet = "Нет подходящих записей.")
{
    vector<const char*> znacheniya;
    int kolvo = parametry.size();
    for (int i = 0; i < kolvo; i++)
    {
        znacheniya.push_back(parametry[i].c_str());
    }

    PGresult* rezultat = PQexecParams(db, sql.c_str(), kolvo, nullptr, znacheniya.data(), nullptr, nullptr, 0);

    if (rezultat == nullptr)
    {
        cout << PQerrorMessage(db);
        return;
    }

    if (PQresultStatus(rezultat) != PGRES_TUPLES_OK)
    {
        const char* kod = PQresultErrorField(rezultat, PG_DIAG_SQLSTATE);
        const char* ogranichenie = PQresultErrorField(rezultat, PG_DIAG_CONSTRAINT_NAME);
        if (kod != nullptr && string(kod) == "22003")
        {
            cout << "Число слишком большое для этой операции.\n";
        }
        else if (ogranichenie != nullptr && string(ogranichenie) == "kategorii_nazvanie_key")
        {
            cout << "Категория с таким названием уже существует.\n";
        }
        else
        {
            cout << "Ошибка запроса: " << PQresultErrorMessage(rezultat);
        }
        PQclear(rezultat);
        return;
    }

    int stroki = PQntuples(rezultat);
    int stolbtsy = PQnfields(rezultat);

    if (stroki == 0)
    {
        cout << pustoyOtvet << '\n';
        PQclear(rezultat);
        return;
    }

    for (int stolbets = 0; stolbets < stolbtsy; stolbets++)
    {
        if (stolbets > 0) cout << " | ";
        cout << PQfname(rezultat, stolbets);
    }
    cout << '\n';

    for (int stroka = 0; stroka < stroki; stroka++)
    {
        for (int stolbets = 0; stolbets < stolbtsy; stolbets++)
        {
            if (stolbets > 0) cout << " | ";
            cout << PQgetvalue(rezultat, stroka, stolbets);
        }
        cout << '\n';
    }

    PQclear(rezultat);
}

void pokazatTovary(PGconn* db)
{
    string rezhim = vvesti("1. В наличии  2. Все товары (Enter — в наличии): ");
    if (rezhim.empty()) rezhim = "1";
    if (rezhim != "1" && rezhim != "2")
    {
        cout << "Введите 1 или 2.\n";
        return;
    }

    string sql = R"(
        SELECT t.nomer AS "ID", t.nazvanie AS "Товар", t.tsena AS "Цена",
               t.kolichestvo AS "Остаток", k.nazvanie AS "Категория"
        FROM tovary t
        INNER JOIN kategorii k ON t.nomer_kategorii = k.nomer
        WHERE $1 = '2' OR t.kolichestvo > 0
        ORDER BY t.nomer
    )";

    if (rezhim == "1")
    {
        vypolnitZapros(db, sql, {rezhim}, "Товаров в наличии нет. Чтобы увидеть все карточки, выберите режим 2.");
    }
    else
    {
        vypolnitZapros(db, sql, {rezhim}, "Товаров пока нет.");
    }
}

void pokazatKategorii(PGconn* db)
{
    string sql = R"(
        SELECT nomer AS "ID", nazvanie AS "Категория"
        FROM kategorii
        ORDER BY nomer
    )";

    vypolnitZapros(db, sql, {}, "Категорий пока нет. Добавьте категорию через пункт 4.");
}

void poschitatStoimost(PGconn* db)
{
    string sql = R"(
        SELECT COALESCE(SUM(tsena * kolichestvo), 0) AS "Стоимость товаров"
        FROM tovary
    )";

    vypolnitZapros(db, sql, {});
}

void dobavitKategoriyu(PGconn* db)
{
    string nazvanie = vvesti("Название категории: ");
    if (nazvanie.empty())
    {
        cout << "Введите название категории.\n";
        return;
    }

    string sql = R"(
        INSERT INTO kategorii (nazvanie)
        VALUES ($1)
        ON CONFLICT (nazvanie) DO NOTHING
        RETURNING nomer AS "ID категории", nazvanie AS "Категория"
    )";

    vypolnitZapros(db, sql, {nazvanie}, "Категория с таким названием уже существует. Посмотреть её можно через пункт 2.");
}

void udalitKategoriyu(PGconn* db)
{
    string nomer = vvesti("ID категории (см. пункт 2): ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID категории.\n";
        return;
    }

    string sql = R"(
        WITH udalena AS (
            DELETE FROM kategorii k
            WHERE k.nomer = $1
              AND NOT EXISTS (SELECT 1 FROM tovary t WHERE t.nomer_kategorii = k.nomer)
            RETURNING nazvanie
        )
        SELECT CASE
            WHEN EXISTS (SELECT 1 FROM udalena)
                THEN (SELECT 'Категория «' || nazvanie || '» удалена.' FROM udalena)
            WHEN EXISTS (SELECT 1 FROM kategorii WHERE nomer = $1)
                THEN 'В категории есть карточки товаров. Удалите их через пункт 11 или перенесите через пункт 8.'
            ELSE 'Категория с таким ID не найдена.'
        END AS "Результат"
    )";

    vypolnitZapros(db, sql, {nomer});
}

void sozdatTovar(PGconn* db)
{
    string nazvanie = vvesti("Название товара: ");
    if (nazvanie.empty())
    {
        cout << "Введите название товара.\n";
        return;
    }

    string tsena = vvesti("Цена: ");
    if (!proveritTsenu(tsena))
    {
        cout << "Введите цену от нуля, до двух знаков после точки или запятой.\n";
        return;
    }
    string kategoriya = vvesti("Название категории: ");
    if (kategoriya.empty())
    {
        cout << "Введите название категории. Список категорий в пункте 2.\n";
        return;
    }

    string sql = R"(
        INSERT INTO tovary (nazvanie, tsena, nomer_kategorii)
        SELECT $1, $2, nomer
        FROM kategorii
        WHERE nazvanie = $3
        RETURNING nomer AS "ID нового товара", nazvanie AS "Товар", kolichestvo AS "Остаток"
    )";

    vypolnitZapros(db, sql, {nazvanie, tsena, kategoriya}, "Сначала создайте эту категорию через пункт 4.");
}

void dobavitVMagazin(PGconn* db)
{
    string nomer = vvesti("ID товара (см. пункт 1): ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID товара.\n";
        return;
    }
    string kolichestvo = vvesti("Сколько добавить: ");
    if (!polozhitelnoeChislo(kolichestvo))
    {
        cout << "Введите целое количество больше нуля.\n";
        return;
    }

    // Остаток и запись о поступлении меняются вместе, одним запросом.
    string sql = R"(
        WITH izmenenie AS (
            UPDATE tovary SET kolichestvo = kolichestvo + $2::integer
            WHERE nomer = $1 AND $2::integer > 0
            RETURNING nomer
        )
        INSERT INTO postupleniya (nomer_tovara, kolichestvo)
        SELECT nomer, $2::integer FROM izmenenie
        RETURNING nomer_tovara AS "ID товара", kolichestvo AS "Добавлено"
    )";

    vypolnitZapros(db, sql, {nomer, kolichestvo}, "Товар с таким ID не найден. Найдите его через пункт 1.");
}

void prodatTovar(PGconn* db)
{
    string nomer = vvesti("ID товара: ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID товара.\n";
        return;
    }
    string kolichestvo = vvesti("Сколько продать: ");
    if (!polozhitelnoeChislo(kolichestvo))
    {
        cout << "Введите целое количество больше нуля.\n";
        return;
    }

    string sql = R"(
        WITH izmenenie AS (
            UPDATE tovary SET kolichestvo = kolichestvo - $2::integer
            WHERE nomer = $1 AND $2::integer > 0 AND kolichestvo >= $2::integer
            RETURNING nomer
        )
        INSERT INTO prodazhi (nomer_tovara, kolichestvo)
        SELECT nomer, $2::integer FROM izmenenie
        RETURNING nomer_tovara AS "ID товара", kolichestvo AS "Продано"
    )";

    vypolnitZapros(db, sql, {nomer, kolichestvo}, "Товар не найден или его не хватает для продажи. Проверьте остаток в пункте 1.");
}

void pokazatIstoriyuTsen(PGconn* db)
{
    string nomer = vvesti("ID товара: ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID товара.\n";
        return;
    }

    string sql = R"(
        SELECT staraya_tsena AS "Старая цена", novaya_tsena AS "Новая цена"
        FROM istoriya_tsen
        WHERE nomer_tovara = $1
        ORDER BY nomer
    )";

    vypolnitZapros(db, sql, {nomer}, "Для этого ID нет записей об изменении цены.");
}

static void izmenitTsenu(PGconn* db, const string& nomer)
{
    string tsena = vvesti("Новая цена: ");
    if (!proveritTsenu(tsena))
    {
        cout << "Введите цену от нуля, до двух знаков после точки или запятой.\n";
        return;
    }

    // Сохраняем прежнюю цену и обновляем товар одним запросом.
    string sql = R"(
        WITH prezhnyaya AS (
            SELECT nomer, tsena
            FROM tovary
            WHERE nomer = $1
            FOR UPDATE
        ), izmenenie AS (
            UPDATE tovary t SET tsena = $2
            FROM prezhnyaya p
            WHERE t.nomer = p.nomer AND p.tsena <> $2::numeric(10, 2)
            RETURNING t.nomer, p.tsena AS staraya_tsena, t.tsena AS novaya_tsena
        )
        INSERT INTO istoriya_tsen (nomer_tovara, staraya_tsena, novaya_tsena)
        SELECT nomer, staraya_tsena, novaya_tsena FROM izmenenie
        RETURNING nomer_tovara AS "ID товара",
                  staraya_tsena AS "Старая цена", novaya_tsena AS "Новая цена"
    )";

    vypolnitZapros(db, sql, {nomer, tsena}, "Товар не найден или цена уже такая.");
}

void udalitTovar(PGconn* db)
{
    string nomer = vvesti("ID товара (см. пункт 1): ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID товара.\n";
        return;
    }

    cout << "Удалятся карточка, остаток и история товара.\n";
    if (vvesti("Введите «да», чтобы удалить: ") != "да")
    {
        cout << "Удаление отменено.\n";
        return;
    }

    string sql = R"(
        DELETE FROM tovary WHERE nomer = $1
        RETURNING nomer AS "ID удалённого товара", nazvanie AS "Товар"
    )";
    vypolnitZapros(db, sql, {nomer}, "Товар с таким ID не найден.");
}

void izmenitTovar(PGconn* db)
{
    string nomer = vvesti("ID товара (см. пункт 1): ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID товара.\n";
        return;
    }

    string rezhim = vvesti("1. Изменить цену  2. Изменить название и категорию: ");
    if (rezhim == "1")
    {
        izmenitTsenu(db, nomer);
        return;
    }
    if (rezhim != "2")
    {
        cout << "Введите 1 или 2.\n";
        return;
    }

    string nazvanie = vvesti("Название товара: ");
    if (nazvanie.empty())
    {
        cout << "Введите название товара.\n";
        return;
    }

    string kategoriya = vvesti("ID категории (см. пункт 2): ");
    if (!polozhitelnoeChislo(kategoriya))
    {
        cout << "Введите положительный целый ID категории.\n";
        return;
    }

    string sql = R"(
        UPDATE tovary t
        SET nazvanie = $2, nomer_kategorii = k.nomer
        FROM kategorii k
        WHERE t.nomer = $1 AND k.nomer = $3
        RETURNING t.nomer AS "ID товара", t.nazvanie AS "Товар", k.nazvanie AS "Категория"
    )";
    vypolnitZapros(db, sql, {nomer, nazvanie, kategoriya}, "Товар или категория с таким ID не найдены.");
}

void pereimenovatKategoriyu(PGconn* db)
{
    string nomer = vvesti("ID категории (см. пункт 2): ");
    if (!polozhitelnoeChislo(nomer))
    {
        cout << "Введите положительный целый ID категории.\n";
        return;
    }

    string nazvanie = vvesti("Новое название: ");
    if (nazvanie.empty())
    {
        cout << "Введите название категории.\n";
        return;
    }

    string sql = R"(
        UPDATE kategorii SET nazvanie = $2
        WHERE nomer = $1
        RETURNING nomer AS "ID категории", nazvanie AS "Категория"
    )";
    vypolnitZapros(db, sql, {nomer, nazvanie}, "Категория с таким ID не найдена.");
}
