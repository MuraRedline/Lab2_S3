#include "queue.h"

// Инициализация очереди
void initQueue(Queue& queue) {
    // Обнуляем оба конца очереди
    queue.front = nullptr;
    queue.rear = nullptr;
}

// Добавление элемента в очередь
void enqueue(Queue& queue, TreeNode* value) {
    // Новый элемент становится хвостом очереди
    QueueNode* newNode = new QueueNode;
    newNode->data = value;
    newNode->next = nullptr;
    if (queue.rear == nullptr) {
        queue.front = queue.rear = newNode;
        return;
    }
    queue.rear->next = newNode;
    queue.rear = newNode;
}

// Удаление элемента из очереди
TreeNode* dequeue(Queue& queue) {
    // Сохраняем указатель на дерево перед удалением узла очереди
    if (queue.front == nullptr) return nullptr;
    QueueNode* temp = queue.front;
    TreeNode* data = temp->data;
    queue.front = queue.front->next;
    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }
    delete temp;
    return data;
}

// Проверка, пуста ли очередь
bool isQueueEmpty(const Queue& queue) {
    // Отсутствие головы означает отсутствие элементов
    return queue.front == nullptr;
}

// Получение размера очереди
int getQueueSize(const Queue& queue) {
    // Обходим очередь без изменения связей
    int size = 0;
    QueueNode* current = queue.front;
    while (current != nullptr) {
        size++;
        current = current->next;
    }
    return size;
}
