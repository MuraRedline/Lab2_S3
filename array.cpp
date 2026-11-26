#include "array.h"

// Создание числового массива по образцу массива из ЛР1
SimpleArray::SimpleArray(int cap) : data(nullptr), size(0), capacity(cap) {
    if (cap <= 0) throw string("Вместимость должна быть положительной.");
    data = new int[capacity](); // Выделяем память и заполняем нулями
}

// Освобождение памяти массива
SimpleArray::~SimpleArray() {
    delete[] data; // Освобождаем массив, созданный через new[]
}

// Добавление элемента в массив
void arrayAdd(SimpleArray& array, int value) {
    // Проверяем свободное место перед записью
    if (array.size < array.capacity) {
        array.data[array.size++] = value;
        cout << "Элемент " << value << " добавлен в массив." << endl;
    } else {
        throw string("Массив переполнен. Добавление невозможно.");
    }
}

// Вывод содержимого массива
void printArray(const SimpleArray& array) {
    // Читаем только занятые позиции до size
    cout << "Массив: [ ";
    for (int i = 0; i < array.size; i++) {
        cout << array.data[i] << " ";
    }
    cout << "]" << endl;
}

// Нахождение всех подмассивов, сумма которых равна заданному числу
void findSubarraysWithSum(const SimpleArray& array, long long targetSum) {
    // Для каждого начала накапливаем сумму вправо
    bool found = false;
    cout << "Подмассивы с суммой " << targetSum << ":" << endl;

    for (int start = 0; start < array.size; start++) {
        long long currentSum = 0; // Сумма может выходить за диапазон int
        for (int end = start; end < array.size; end++) {
            currentSum += array.data[end];
            if (currentSum == targetSum) {
                found = true;
                cout << "[ ";
                for (int i = start; i <= end; i++) {
                    cout << array.data[i] << " ";
                }
                cout << "]" << endl;
            }
        }
    }

    if (!found) {
        cout << "Нет подмассивов с суммой " << targetSum << "." << endl;
    }
}
