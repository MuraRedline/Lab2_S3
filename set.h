#pragma once

#include <iostream>
#include <string>
using namespace std;

// Структура множества
struct Set {
    string* keys;
    int capacity;
    int size;

    Set(int cap); // Конструктор
    ~Set();       // Деструктор
};

// Функции для работы с множеством
void setAdd(Set& set, int value, bool showMessage = true);
void setDel(Set& set, int value);
bool setContains(const Set& set, int value);
void printSet(const Set& set);
void splitSetWithMinDifference(const Set& set, Set& subset1, Set& subset2);

