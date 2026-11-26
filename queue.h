#pragma once

#include <iostream>
#include <string>
using namespace std;

#include "tree.h"

// Очередь для уровневого обхода
struct QueueNode {
    TreeNode* data;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

// Функции работы с очередью
void initQueue(Queue& queue);
void enqueue(Queue& queue, TreeNode* value);
TreeNode* dequeue(Queue& queue);
bool isQueueEmpty(const Queue& queue);
int getQueueSize(const Queue& queue);

