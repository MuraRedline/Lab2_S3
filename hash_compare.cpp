#include "hash_compare.h"

// Проверка вставки и поиска методом цепочек
bool testChainTable(HashTable& table, const string* keys, int count) {
    // Записываем все ключи
    for (int i = 0; i < count; ++i) {
        hashTableInsert(table, keys[i], i);
    }
    // Каждый ключ ищем десять раз и складываем найденные значения
    long long sum = 0;
    for (int repeat = 0; repeat < 10; ++repeat) {
        for (int i = 0; i < count; ++i) {
            sum += hashTableGet(table, keys[i]);
        }
    }
    cout << "Цепочки | " << table.capacity << " | " << table.restructures << endl;
    return sum == 10LL * count * (count - 1) / 2;
}

// Проверка вставки и поиска методом кукушки
bool testCuckooTable(CuckooHashTable& table, const string* keys, int count) {
    // Используем такой же набор ключей и порядок вставки
    for (int i = 0; i < count; ++i) {
        cuckooInsert(table, keys[i], i);
    }
    // Повторяем те же запросы поиска, что и для цепочек
    long long sum = 0;
    for (int repeat = 0; repeat < 10; ++repeat) {
        for (int i = 0; i < count; ++i) {
            sum += cuckooGet(table, keys[i]);
        }
    }
    cout << "Кукушка | " << table.capacity << " | " << table.restructures << endl;
    return sum == 10LL * count * (count - 1) / 2;
}

// Подсчет максимального количества узлов в одном бакете
int maxChainLength(const HashTable& table) {
    int longest = 0;
    // По очереди обходим каждый связный список
    for (int i = 0; i < table.capacity; ++i) {
        int length = 0;
        HashNode* current = table.buckets[i];
        while (current != nullptr) {
            ++length;
            current = current->next;
        }
        if (length > longest) longest = length;
    }
    return longest;
}

// Запуск сравнения двух таблиц
void compareHashTables(int count) {
    if (count <= 0 || count > 1000000) {
        throw string("Количество ключей должно быть от 1 до 1000000.");
    }
    // Подготавливаем общие данные для обеих проверок
    string* keys = new string[count];
    try {
        for (int i = 0; i < count; ++i) {
            keys[i] = "key_" + to_string(i);
        }
        HashTable chain(10);
        CuckooHashTable cuckoo(10);
        cout << "Ключей: " << count << ", успешных поисков: " << 10LL * count << endl;
        cout << "Метод | Вместимость | Перестроения" << endl;
        // Передаем структуру в функцию, как в остальных файлах лабораторной
        bool chainCorrect = testChainTable(chain, keys, count);
        bool cuckooCorrect = testCuckooTable(cuckoo, keys, count);
        cout << "Максимальная длина цепочки: " << maxChainLength(chain) << endl;
        cout << "Контроль результатов: "
             << (chainCorrect && cuckooCorrect ? "успешно" : "ошибка") << endl;
    } catch (...) {
        delete[] keys;
        throw;
    }
    delete[] keys;
}
