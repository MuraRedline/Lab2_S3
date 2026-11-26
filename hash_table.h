#pragma once

#include <iostream>
#include <string>
using namespace std;

// Узел хеш-таблицы с методом цепочек
struct HashNode {
    string key;
    int value;
    HashNode* next;
};

// Хеш-таблица с методом цепочек
struct HashTable {
    HashNode** buckets;
    int capacity;
    int size;
    int restructures;

    HashTable(int cap = 10);
    ~HashTable();
};

// Функции для работы с хеш-таблицей
void deleteHashTable(HashTable& table);
void initHashTable(HashTable& table, int capacity);
int hashFunction(const string& key, int capacity);
void hashTableInsert(HashTable& table, const string& key, int value);
int hashTableGet(const HashTable& table, const string& key);
void restructureHashTable(HashTable& table);
void printHashTable(const HashTable& table);

