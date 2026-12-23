#include "handlers.h"
#include "Stack.h"
#include "Set.h"
#include "HashTable.h"
#include "Queue.h"

std::string handleSet(Command command, const std::string &name, std::stringstream &ss, json &db)
{
    if (!db.contains(name))
    {
        db[name]["type"] = "set";
        db[name]["data"] = json::array();
    }

    if (db[name]["type"] != "set")
    {
        return "Структура имеет другой тип\n";
    }

    Set mySet;

    for (const auto &item : db[name]["data"])
    {
        mySet.add(item.get<std::string>());
    }

    std::string value;
    std::string result;

    if (command == Command::SADD)
    {
        ss >> value;

        if (value == "")
        {
            return "Нельзя добавить пустой элемент\n";
        }
        else
        {
            if (mySet.search(value))
            {
                result = "Элемент уже существует\n";
            }
            else
            {
                mySet.add(value);
                result = value + "\n";
            }
        }
    }

    if (command == Command::SREM)
    {
        ss >> value;

        if (value == "")
        {
            return "Нельзя удалить пустой элемент\n";
        }
        else
        {
            if (mySet.remove(value))
            {
                result = value + "\n";
            }
            else
            {
                result = "Элемент не найден\n";
            }
        }
    }

    if (command == Command::SISMEMBER)
    {
        ss >> value;

        if (value == "")
        {
            return "Нельзя найти пустой элемент\n";
        }

        if (mySet.search(value))
        {
            result = "TRUE\n";
        }
        else
        {
            result = "FALSE\n";
        }
    }

    json data = json::array();

    for (size_t i = 0; i < mySet.getCapacity(); i++)
    {
        for (NodeSet *current = mySet.getTable()[i]; current != nullptr; current = current->next)
        {
            data.push_back(current->value);
        }
    }

    db[name]["data"] = data;

    return result;
}

std::string handleStack(Command command, const std::string &name, std::stringstream &ss, json &db)
{
    if (!db.contains(name))
    {
        db[name]["type"] = "stack";
        db[name]["data"] = json::array();
    }

    if (db[name]["type"] != "stack")
    {
        return "Структура имеет другой тип\n";
    }

    Stack myStack;

    for (size_t i = db[name]["data"].size(); i > 0; i--)
    {
        myStack.push(db[name]["data"][i - 1].get<std::string>());
    }

    std::string value;
    std::string result;

    if (command == Command::SPUSH)
    {
        ss >> value;

        if (value == "")
        {
            return "Нельзя добавить пустой элемент\n";
        }
        else
        {
            myStack.push(value);
            result = value + "\n";
        }
    }

    if (command == Command::SPOP)
    {
        if (myStack.isEmptyStack())
        {
            return "Стек пуст\n";
        }
        else
        {
            std::string valueForSpop = myStack.pop();
            result = valueForSpop + "\n";
        }
    }

    json data = json::array();

    for (SNode *current = myStack.getHead(); current != nullptr; current = current->next)
    {
        data.push_back(current->a);
    }

    db[name]["data"] = data;

    return result;
}

std::string handleQueue(Command command, const std::string &name, std::stringstream &ss, json &db)
{
    if (!db.contains(name))
    {
        db[name]["type"] = "queue";
        db[name]["data"] = json::array();
    }

    if (db[name]["type"] != "queue")
    {
        return "Структура имеет другой тип\n";
    }

    Queue myQueue;

    for (const auto &item : db[name]["data"])
    {
        myQueue.push(item.get<std::string>());
    }

    std::string value;
    std::string result;

    if (command == Command::QPUSH)
    {
        ss >> value;

        if (value == "")
        {
            return "Нельзя добавить пустой элемент\n";
        }
        else
        {
            myQueue.push(value);
            result = value + "\n";
        }
    }

    if (command == Command::QPOP)
    {
        if (myQueue.isEmptyQ())
        {
            return "Очередь пустая\n";
        }
        else
        {
            std::string valueForQpop = myQueue.pop();
            result = valueForQpop + "\n";
        }
    }

    json data = json::array();

    for (QNode *current = myQueue.getHead(); current != nullptr; current = current->next)
    {
        data.push_back(current->a);
    }

    db[name]["data"] = data;

    return result;
}

std::string handleHT(Command command, const std::string &name, std::stringstream &ss, json &db)
{
    if (!db.contains(name))
    {
        db[name]["type"] = "hashtable";
        db[name]["data"] = json::object();
    }

    if (db[name]["type"] != "hashtable")
    {
        return "Структура имеет другой тип\n";
    }

    HashTable myHT;

    for (auto it = db[name]["data"].begin();
         it != db[name]["data"].end(); ++it)
    {
        myHT.add(it.key(), it.value().get<std::string>());
    }

    std::string key, value;
    std::string result;

    if (command == Command::HSET)
    {
        ss >> key >> value;

        if (key.empty() || value.empty())
        {
            return "Укажите ключ и значение\n";
        }
        else
        {
            myHT.add(key, value);
            result = key + " " + value + "\n";
        }
    }

    if (command == Command::HDEL)
    {
        ss >> key;

        if (key.empty())
        {
            return "Укажите ключ\n";
        }
        else
        {
            if (myHT.search(key))
            {
                value = myHT.get(key);
                myHT.remove(key);
                result = key + " " + value + "\n";
            }
            else
            {
                result = "Ключ не найден\n";
            }
        }
    }

    if (command == Command::HGET)
    {
        ss >> key;

        if (key.empty())
        {
            return "Укажите ключ\n";
        }

        if (myHT.search(key))
        {
            result = myHT.get(key) + "\n";
        }
        else
        {
            result = "Ключ не найден\n";
        }
    }

    json data = json::object();

    for (size_t i = 0; i < myHT.getCapacity(); i++)
    {
        for (Node *current = myHT.getTable()[i];
             current != nullptr; current = current->next)
        {
            data[current->key] = current->value;
        }
    }

    db[name]["data"] = data;

    return result;
}