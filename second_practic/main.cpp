#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <string>
#include "server.h"
#include <thread>


using namespace std;

int main()
{
    int socketServera = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); // какой формат адресов типо ipv4 ipv6 sock stream значит что по tcp

    if (socketServera == -1)
    {
        cout << "Ошибка создания сокета\n";
        return 1;
    }

    sockaddr_in address{}; // для адреса и порта и работает только с ipv4

    address.sin_family = AF_INET;                     // ipv4
    address.sin_port = htons(6379);                   // порт
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // петлевой адрес, адрес который сам выдает комп

    // связывает сокет с конкретным айпи адресом и портом
    // sockaddr* мы передаем указатель на adress и приводим к типу sockaddr потому что bind принимает только указатель
    if (bind(socketServera, (sockaddr *)&address, sizeof(address)) == -1)
    {
        cout << "Ошибка привязки сокета\n";
        close(socketServera);
        return 1;
    }

    if (listen(socketServera, 5) == -1) // 5 обозначает размер очереди подключений может быть произвольное
    {
        cout << "Ошибка прослушивания\n";
        close(socketServera);
        return 1;
    }

    while (true)
    {
        cout << "Ожидание подключения...\n";

        int clientSocket = accept(socketServera, nullptr, nullptr); // accept может принять айпи клиента и размер стурктуры оно нам не нужно

        if (clientSocket == -1)
        {
            cout << "Ошибка подключения\n";
            continue;
        }

        thread moreClient (handleClient, clientSocket); 
        moreClient.detach();
    }

    close(socketServera);
    return 0;
}