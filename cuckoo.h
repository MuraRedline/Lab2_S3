#pragma once

#include <iostream>
#include <string>
using namespace std;

// Ячейка хеш-таблицы с хешированием кукушки
struct CuckooEntry {
    string key;
    int value;
    bool occupied;
};

struct CuckooHashTable {
    CuckooEntry* entries;
    int capacity;
    int size;
    int restructures;
    unsigned int seed;
    CuckooHashTable(int cap = 10);
    ~CuckooHashTable();
};

void cuckooInsert(CuckooHashTable& table, const string& key, int value);
int cuckooGet(const CuckooHashTable& table, const string& key);
void restructureCuckooTable(CuckooHashTable& table);
void printCuckooTable(const CuckooHashTable& table);
void compareHashTables(int count);

