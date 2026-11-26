#include "lfu.h"

// Создание пустого LFU-кэша
LFUCache::LFUCache(int cap) {
    head = nullptr;
    capacity = 0;
    size = 0;
    timer = 0;
    // Начальное состояние списка пустое
    initLFUCache(*this, cap);
}

// Удаление LFU-кэша
LFUCache::~LFUCache() {
    // Освобождаем все узлы кэша
    deleteLFUCache(*this);
}

// Освобождение памяти кэша
void deleteLFUCache(LFUCache& cache) {
    // Удаляем голову, пока список не опустеет
    while (cache.head != nullptr) {
        LFUNode* temp = cache.head;
        cache.head = cache.head->next;
        delete temp;
    }
    cache.size = 0;
    cache.timer = 0;
    cache.capacity = 0;
}

// Создание пустого кэша с заданной вместимостью
void initLFUCache(LFUCache& cache, int capacity) {
    // Проверяем вместимость до очистки старых записей
    if (capacity < 0) {
        throw string("Вместимость кэша не может быть отрицательной.");
    }
    deleteLFUCache(cache);
    cache.capacity = capacity;
}

// Поиск узла по ключу
static LFUNode* findLFUNode(const LFUCache& cache, int key) {
    for (LFUNode* node = cache.head; node != nullptr; node = node->next) {
        if (node->key == key) return node;
    }
    return nullptr;
}

// Отмечаем успешное обращение к существующему узлу
static void recordLFUAccess(LFUCache& cache, LFUNode& node) {
    ++node.frequency;
    node.lastUsed = ++cache.timer;
}

// Удаляем самый редкий узел, а при равенстве частот — самый давний
static void evictLFUNode(LFUCache& cache) {
    LFUNode* victim = cache.head;
    LFUNode* victimPrev = nullptr;
    LFUNode* prev = cache.head;
    for (LFUNode* node = prev->next; node != nullptr; node = node->next) {
        if (node->frequency < victim->frequency ||
            (node->frequency == victim->frequency && node->lastUsed < victim->lastUsed)) {
            victim = node;
            victimPrev = prev;
        }
        prev = node;
    }

    if (victimPrev == nullptr) {
        cache.head = victim->next;
    } else {
        victimPrev->next = victim->next;
    }
    delete victim;
    --cache.size;
}

// Добавление и обновление элемента LFU-кэша
void lfuSet(LFUCache& cache, int key, int value) {
    if (cache.capacity == 0) return;

    LFUNode* existing = findLFUNode(cache, key);
    if (existing != nullptr) {
        existing->value = value;
        recordLFUAccess(cache, *existing);
        return;
    }

    // Выделяем память до вытеснения, чтобы при ошибке сохранить старые записи
    LFUNode* newNode = new LFUNode{key, value, 1, cache.timer + 1, nullptr};
    if (cache.size == cache.capacity) {
        evictLFUNode(cache);
    }

    ++cache.timer;
    newNode->next = cache.head;
    cache.head = newNode;
    ++cache.size;
}

// Получение значения с увеличением частоты обращений
int lfuGet(LFUCache& cache, int key) {
    LFUNode* node = findLFUNode(cache, key);
    if (node == nullptr) return -1;

    recordLFUAccess(cache, *node);
    return node->value;
}

// Вывод элементов и частоты обращений
void printLFUCache(const LFUCache& cache) {
    // Показываем значения вместе с частотами
    cout << "LFU-кэш (" << cache.size << "/" << cache.capacity << "): ";
    LFUNode* current = cache.head;
    while (current != nullptr) {
        cout << "[" << current->key << ": " << current->value
             << ", частота: " << current->frequency << "] ";
        current = current->next;
    }
    cout << endl;
}
