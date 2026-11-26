#pragma once

#include "hash_table.h"
#include "cuckoo.h"

// Проверка вставки и поиска в таблице с цепочками
bool testChainTable(HashTable& table, const string* keys, int count);

// Проверка вставки и поиска в таблице кукушки
bool testCuckooTable(CuckooHashTable& table, const string* keys, int count);

// Подсчет самой длинной цепочки
int maxChainLength(const HashTable& table);

// Сравнение двух способов хеширования
void compareHashTables(int count);
