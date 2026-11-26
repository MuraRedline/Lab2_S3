#pragma once

#include <iostream>
#include <string>
using namespace std;

// Структура для массива
struct SimpleArray {
    int* data;
    int size;
    int capacity;

    SimpleArray(int cap = 100);
    ~SimpleArray();
};

// Функции для работы с массивом
void arrayAdd(SimpleArray& array, int value);
void printArray(const SimpleArray& array);
void findSubarraysWithSum(const SimpleArray& array, long long targetSum);

