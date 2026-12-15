#pragma once

#include <string>
#include <map>

struct objectsStruct;

extern std::map<std::string, objectsStruct> functionMap;
extern std::vector<std::string> _objects;
extern std::vector<std::string> _objects4print;
extern std::vector<std::string> _objects4func;
extern std::map<std::string, int> _objects4callback;
