#pragma once
#include "Commands.h"
#include <sstream>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::string handleSet(Command command, const std::string &name, std::stringstream &ss, json &db);
std::string handleStack(Command command, const std::string &name, std::stringstream &ss, json &db);
std::string handleQueue(Command command, const std::string &name, std::stringstream &ss, json &db);
std::string handleHT(Command command, const std::string &name, std::stringstream &ss, json &db);