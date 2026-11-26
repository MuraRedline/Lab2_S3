#include "set.h"
#include "hash_table.h"

// Создание пустого множества
Set::Set(int cap) {
    keys = nullptr;
    capacity = cap;
    size = 0;
    if (cap <= 0) throw string("Вместимость должна быть положительной.");
    keys = new string[capacity]; // Пустая строка обозначает свободную ячейку
}

// Освобождение памяти множества
Set::~Set() {
    delete[] keys; // Все строки уничтожаются вместе с массивом
}

// Поиск ключа или свободного места с линейным пробированием
int setSlot(const Set& set, const string& key, bool insert) {
    int index = hashFunction(key, set.capacity);
    int deleted = -1;
    // Ограничение числа шагов не позволяет зациклиться при заполнении
    for (int step = 0; step < set.capacity; ++step) {
        if (set.keys[index] == key) return index;
        if (set.keys[index].empty()) {
            if (!insert) return -1;
            if (deleted != -1) return deleted;
            return index;
        }
        if (set.keys[index] == "#" && deleted == -1) deleted = index;
        index = (index + 1) % set.capacity;
    }
    if (insert) return deleted;
    return -1;
}

// Увеличение множества с повторным хешированием
void growSet(Set& set) {
    Set expanded(set.capacity * 2);
    for (int i = 0; i < set.capacity; ++i) {
        if (set.keys[i].empty() || set.keys[i] == "#") continue;
        int index = setSlot(expanded, set.keys[i], true);
        expanded.keys[index] = set.keys[i];
    }
    // Меняем массивы местами, старый освободит деструктор expanded
    string* old = set.keys;
    set.keys = expanded.keys;
    expanded.keys = old;
    set.capacity = expanded.capacity;
}

// Добавление нового значения в множество
void setAdd(Set& set, int value, bool showMessage) {
    string key = to_string(value);
    if (setSlot(set, key, false) != -1) {
        if (showMessage) cout << "Элемент " << value << " уже существует в множестве." << endl;
        return;
    }
    // Оставляем свободные ячейки для быстрого поиска
    if ((static_cast<long long>(set.size) + 1) * 10 >= static_cast<long long>(set.capacity) * 7) growSet(set);
    int index = setSlot(set, key, true);
    if (index == -1) throw string("В множестве нет свободного места.");
    set.keys[index] = key;
    ++set.size;
    if (showMessage) cout << "Элемент " << value << " добавлен в множество." << endl;
}

// Удаление значения без разрыва цепочки поиска
void setDel(Set& set, int value) {
    int index = setSlot(set, to_string(value), false);
    if (index == -1) {
        cout << "Элемент " << value << " не найден в множестве." << endl;
        return;
    }
    set.keys[index] = "#"; // Отметку удаленной ячейки поиск пропускает
    --set.size;
    cout << "Элемент " << value << " удалён из множества." << endl;
}

// Проверка наличия значения
bool setContains(const Set& set, int value) {
    // Поиск использует те же позиции, что и добавление
    return setSlot(set, to_string(value), false) != -1;
}

// Вывод всех значений множества
void printSet(const Set& set) {
    cout << "Множество: { ";
    for (int i = 0; i < set.capacity; ++i) {
        // Пустые и удаленные ячейки не являются элементами
        if (!set.keys[i].empty() && set.keys[i] != "#") cout << set.keys[i] << " ";
    }
    cout << "}" << endl;
}

// Освобождение строк вспомогательной таблицы
void deleteSplitTable(bool** dp, int rows) {
    // Нулевые указатели допустимы, если выделение памяти прервалось
    if (dp == nullptr) return;
    for (int i = 0; i < rows; i++) {
        delete[] dp[i];
    }
    delete[] dp;
}

// Собираем действующие элементы множества и считаем их сумму
static long long collectSplitElements(const Set& set, int* elements) {
    long long totalSum = 0;
    int index = 0;
    for (int i = 0; i < set.capacity; ++i) {
        if (set.keys[i].empty() || set.keys[i] == "#") continue;
        int value = stoi(set.keys[i]);
        if (value < 0) throw string("Для разбиения нужны неотрицательные числа.");
        elements[index++] = value;
        totalSum += value;
    }
    return totalSum;
}

// dp[i][sum] показывает, можно ли получить sum из первых i элементов
static void fillSplitTable(bool** dp, const int* elements, int count, int halfSum) {
    dp[0][0] = true;
    for (int i = 1; i <= count; ++i) {
        int value = elements[i - 1];
        for (int sum = 0; sum <= halfSum; ++sum) {
            bool withoutValue = dp[i - 1][sum];
            bool withValue = sum >= value && dp[i - 1][sum - value];
            dp[i][sum] = withoutValue || withValue;
        }
    }
}

// Идем по таблице назад и распределяем элементы между подмножествами
static void restoreSubsets(bool** dp, const int* elements, int count, int remaining,
                           Set& subset1, Set& subset2) {
    for (int i = count; i > 0; --i) {
        int value = elements[i - 1];
        if (remaining >= value && dp[i - 1][remaining - value]) {
            setAdd(subset1, value);
            remaining -= value;
        } else {
            setAdd(subset2, value);
        }
    }
}

// Разбиение на два подмножества с минимальной разницей сумм
void splitSetWithMinDifference(const Set& set, Set& subset1, Set& subset2) {
    int count = set.size;
    int* elements = new int[count];
    bool** dp = nullptr;
    try {
        long long totalSum = collectSplitElements(set, elements);
        long long half = totalSum / 2;
        // Ограничиваем размер таблицы примерно 64 МБ
        if (half + 1 > 64000000LL / (static_cast<long long>(count) + 1)) {
            throw string("Сумма слишком велика для таблицы разбиения.");
        }
        int halfSum = static_cast<int>(half);
        dp = new bool*[count + 1]();
        for (int i = 0; i <= count; ++i) {
            dp[i] = new bool[halfSum + 1]();
        }
        fillSplitTable(dp, elements, count, halfSum);

        // Ищем наибольшую достижимую сумму, не превышающую половину общей
        int closestSum = halfSum;
        while (!dp[count][closestSum]) --closestSum;
        restoreSubsets(dp, elements, count, closestSum, subset1, subset2);

        cout << "Первое подмножество: ";
        printSet(subset1);
        cout << "Второе подмножество: ";
        printSet(subset2);
        cout << "Разница между суммами: " << totalSum - 2LL * closestSum << endl;
    } catch (...) {
        deleteSplitTable(dp, count + 1);
        delete[] elements;
        throw;
    }
    deleteSplitTable(dp, count + 1);
    delete[] elements;
}
