#pragma once

#include <iostream>
#include <string>
using namespace std;

// Узел LFU-кэша
struct LFUNode {
    int key;
    int value;
    unsigned long long frequency;
    unsigned long long lastUsed;
    LFUNode* next;
};

struct LFUCache {
    LFUNode* head;
    int capacity;
    int size;
    unsigned long long timer;

    LFUCache(int cap = 10);
    ~LFUCache();
};

// Функции для работы с LFU-кэшем
void initLFUCache(LFUCache& cache, int capacity);
void deleteLFUCache(LFUCache& cache);
void lfuSet(LFUCache& cache, int key, int value);
int lfuGet(LFUCache& cache, int key);
void printLFUCache(const LFUCache& cache);
