#include "server.h"
#include "Commands.h"
#include "handlers.h"
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <mutex>
#include <fstream>
#include <sstream>

using namespace std;

mutex Mutex;

string priemkaComandy(const string &query)
{
    stringstream ss(query);

    string cmd, name;

    ss >> cmd >> name;

    Command command = toCommand(cmd);

    if (command == Command::UNKNOWN)
    {
        return "Неизвестная команда\n";
    }

    if (name.empty())
    {
        return "Укажите имя структуры\n";
    }

    string result;

    Mutex.lock();

    try
    {
        json bdshka = json::object();

        ifstream in("maki.json");

        if (in.is_open() && in.peek() != EOF)
        {
            bdshka = json::parse(in);
        }

        in.close();

        switch (command)
        {
        case Command::SADD:
        case Command::SREM:
        case Command::SISMEMBER:
            result = handleSet(command, name, ss, bdshka);
            break;

        case Command::SPUSH:
        case Command::SPOP:
            result = handleStack(command, name, ss, bdshka);
            break;

        case Command::QPUSH:
        case Command::QPOP:
            result = handleQueue(command, name, ss, bdshka);
            break;

        case Command::HSET:
        case Command::HDEL:
        case Command::HGET:
            result = handleHT(command, name, ss, bdshka);
            break;
        }

        ofstream out("maki.json");

        if (!out.is_open())
        {
            result = "Не удалось открыть файл для записи\n";
        }
        else
        {
            out << bdshka.dump(4);
            out.close();

            if (!out)
            {
                result = "Ошибка сохранения файла\n";
            }
        }
    }
    catch (...)
    {
        result = "Ошибка работы с файлом\n";
    }

    Mutex.unlock();

    return result;
}

void handleClient(int clientSocket)
{
    cout << "Клиент подключился\n";

    string comanda;

    while (true)
    {
        string buffer(1024, '\0'); // хранение инфы который дал пользователь

        int bytes = recv(clientSocket, buffer.data(), buffer.size(), 0);

        if (bytes <= 0)
        {
            break;
        }

        buffer.resize(bytes);

        for (char symbol : buffer)
        {
            if (symbol == '\n')
            {
                cout << "Получено: " << comanda << endl;

                string result = priemkaComandy(comanda);

                send(clientSocket, result.data(), result.size(), 0);

                comanda.clear();
            }
            else
            {
                comanda += symbol;
            }
        }
    }

    close(clientSocket);
}