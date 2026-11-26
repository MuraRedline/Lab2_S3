#pragma once

#include "stack.h"
#include "set.h"
#include "array.h"
#include "tree.h"
#include "queue.h"
#include "hash_table.h"
#include "cuckoo.h"
#include "lfu.h"

// Узел списка именованных структур по образцу ЛР1
struct DataName {
    string name;
    char type;
    Stack stack;
    Set* set;
    SimpleArray* array;
    TreeNode* tree;
    HashTable* hash;
    CuckooHashTable* cuckoo;
    bool useCuckoo;
    LFUCache* cache;
    DataName* next;
};

DataName* findData(DataName* data, char type, const string& name);
DataName* addData(DataName*& data, char type, const string& name);
void deleteData(DataName*& data);
