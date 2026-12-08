#pragma once
#include <postgresql/libpq-fe.h>

void pokazatTovary(PGconn* db);
void pokazatKategorii(PGconn* db);
void poschitatStoimost(PGconn* db);
void dobavitKategoriyu(PGconn* db);
void dobavitVMagazin(PGconn* db);
void prodatTovar(PGconn* db);
void sozdatTovar(PGconn* db);
void pokazatIstoriyuTsen(PGconn* db);
void udalitKategoriyu(PGconn* db);
void udalitTovar(PGconn* db);
void izmenitTovar(PGconn* db);
void pereimenovatKategoriyu(PGconn* db);
