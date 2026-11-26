#include "DataName.h"
#include <fstream>
#include <sstream>
#include <cerrno>
#include <cstdio>

struct CommandInfo {
    const char* name;
    char type;
    int arguments;
    bool creates;
};

const CommandInfo commandTable[] = {
    {"SPUSH", 'S', 1, true}, {"SPOP", 'S', 0, false},
    {"SETADD", 'E', 1, true}, {"SETDEL", 'E', 1, false},
    {"SET_AT", 'E', 1, false}, {"SPLIT", 'E', 0, false},
    {"AADD", 'A', 1, true}, {"ASUM", 'A', 1, false},
    {"TADD", 'T', 1, true}, {"FREE", 'T', 0, false},
    {"METHOD", 'H', 1, true}, {"HADD", 'H', 2, true},
    {"HGET", 'H', 1, false},
    {"HINFO", 'H', 0, false},
    {"CAP", 'L', 1, true}, {"SET", 'L', 2, true},
    {"GET", 'L', 1, false}
};

static const CommandInfo* findCommand(const string& operation) {
    for (const CommandInfo& info : commandTable) {
        if (operation == info.name) return &info;
    }
    return nullptr;
}

static bool isCommand(const string& word) {
    return findCommand(word) || word == "HSET" || word == "HPRINT" ||
           word == "PRINT" || word == "CLEAR" || word == "CREATE" ||
           word == "EVAL" || word == "COMPARE";
}

// Разбор команды с поддержкой значений в кавычках
static bool readWord(istringstream& input, string& word) {
    input >> ws;
    if (input.eof()) return false;
    if (input.peek() != '"') {
        input >> word;
    } else {
        input.get();
        word.clear();
        char symbol;
        while (input.get(symbol) && symbol != '"') {
            if (symbol == '\\' && !input.get(symbol)) break;
            word += symbol;
        }
        if (!input) throw string("Не закрыты кавычки.");
    }
    if (word.find_first_of("\n\r") != string::npos) throw string("Команда должна занимать одну строку.");
    return true;
}

static bool isExitCommand(const string& command) {
    istringstream input(command);
    string word;
    return readWord(input, word) && word == "EXIT" && !readWord(input, word);
}

// Строгое чтение числа для команд
static long long readNumber(const string& text, bool wide = false) {
    size_t used = 0;
    long long value;
    try {
        value = wide ? stoll(text, &used) : stoi(text, &used);
    } catch (const exception&) {
        throw string("Ожидается целое число допустимого размера: " + text);
    }
    if (used != text.size()) throw string("Ожидается целое число: " + text);
    return value;
}

// Проверка имени перед поиском или созданием
static void checkName(const string& name) {
    // Имена читаются одним словом, значения могут содержать пробелы
    if (name.empty() || name.find_first_of(" \t\r\n") != string::npos) {
        throw string("Имя структуры должно быть непустым и без пробелов.");
    }
}

// Получение именованного экземпляра
static DataName* getData(DataName*& data, char type, const string& name, bool create) {
    checkName(name);
    DataName* current = findData(data, type, name);
    // Новое имя создается только командой добавления или явного создания
    if (!current && create) current = addData(data, type, name);
    if (!current) throw string("Структура не найдена: " + name);
    return current;
}

// Вывод одной структуры в зависимости от типа
static void printData(DataName* current) {
    cout << "[" << current->type << " " << current->name << "] ";
    // Очередь используется внутри обхода дерева
    switch (current->type) {
        case 'S': printStack(current->stack); break;
        case 'E': printSet(*current->set); break;
        case 'A': printArray(*current->array); break;
        case 'T': snakeOrderTraversal(current->tree); break;
        case 'H':
            if (current->useCuckoo) printCuckooTable(*current->cuckoo);
            else printHashTable(*current->hash);
            break;
        case 'L': printLFUCache(*current->cache); break;
    }
}

// Выполнение операции выбранного экземпляра
static bool runOperation(DataName* current, const string& operation,
                         const string* arguments, const long long* numbers) {
    // Значения уже проверены до изменения структуры
    if (current->type == 'S') {
        if (operation == "SPUSH") push(current->stack, arguments[0]);
        else {
            if (!current->stack.top) throw string("Стек пуст.");
            pop(current->stack);
        }
    } else if (current->type == 'E') {
        if (operation == "SPLIT") {
            Set first(current->set->capacity), second(current->set->capacity);
            splitSetWithMinDifference(*current->set, first, second);
        } else {
            int value = static_cast<int>(numbers[0]);
            if (operation == "SETADD") setAdd(*current->set, value);
            else if (operation == "SETDEL") setDel(*current->set, value);
            else cout << (setContains(*current->set, value) ? "TRUE" : "FALSE") << endl;
        }
        return false;
    } else if (current->type == 'A') {
        if (operation == "AADD") arrayAdd(*current->array, static_cast<int>(numbers[0]));
        else findSubarraysWithSum(*current->array, numbers[0]);
        return false;
    } else if (current->type == 'T') {
        if (operation == "TADD") current->tree = addNode(current->tree, static_cast<int>(numbers[0]));
        else {
            freeTree(current->tree);
            current->tree = nullptr;
        }
    } else if (current->type == 'H') {
        if (operation == "METHOD") current->useCuckoo = arguments[0] == "CUCKOO";
        else if (operation == "HADD") {
            int value = static_cast<int>(numbers[1]);
            if (current->useCuckoo) cuckooInsert(*current->cuckoo, arguments[0], value);
            else hashTableInsert(*current->hash, arguments[0], value);
        } else if (operation == "HGET") {
            cout << (current->useCuckoo ? cuckooGet(*current->cuckoo, arguments[0]) : hashTableGet(*current->hash, arguments[0])) << endl;
            return false;
        } else {
            cout << "Метод: " << (current->useCuckoo ? "кукушка" : "цепочки")
                 << ", размер: " << (current->useCuckoo ? current->cuckoo->size : current->hash->size)
                 << ", вместимость: " << (current->useCuckoo ? current->cuckoo->capacity : current->hash->capacity)
                 << ", перестроения: " << (current->useCuckoo ? current->cuckoo->restructures : current->hash->restructures) << endl;
            return false;
        }
    } else if (current->type == 'L') {
        int key = static_cast<int>(numbers[0]);
        if (operation == "CAP") initLFUCache(*current->cache, key);
        else if (operation == "SET") lfuSet(*current->cache, key, static_cast<int>(numbers[1]));
        else {
            cout << lfuGet(*current->cache, key) << endl;
            return false;
        }
    }
    return true;
}

// Обработка команд с именами по образцу main.cpp первой лабораторной
static bool executeCommand(DataName*& data, const string& command, bool onlySets) {
    istringstream input(command);
    string operation;
    if (!readWord(input, operation)) return false;
    if (operation.empty()) throw string("Укажите команду.");
    char type = 0;
    // Как в ЛР1, первое слово может задавать тип своей первой буквой.
    if (!isCommand(operation) && string("SEATHL").find(operation.front()) != string::npos) {
        type = operation[0];
        if (!readWord(input, operation)) throw string("После буквы типа нужна команда.");
    }

    if (operation == "HSET") operation = "HADD";
    if (operation == "HPRINT") {
        if (type && type != 'H') throw string("Используйте H PRINT имя.");
        type = 'H';
        operation = "PRINT";
    }

    const CommandInfo* info = findCommand(operation);
    if (onlySets && ((type && type != 'E') ||
        (info && info->type != 'E') || operation == "EVAL" || operation == "COMPARE")) {
        throw string("--query поддерживает только команды множества.");
    }

    if (operation == "EVAL") {
        string expression, word;
        while (readWord(input, word)) expression += word + " ";
        if ((type && type != 'S') || expression.empty()) throw string("Формат: S EVAL выражение");
        string result = LogicalPostfix(expression);
        cout << "Результат выражения: " << result << endl;
        return false;
    }

    // Остальные команды принимают не больше имени и двух аргументов.
    constexpr int maxWords = 3;
    string words[maxWords + 1];
    int wordCount = 0;
    while (wordCount <= maxWords && readWord(input, words[wordCount])) ++wordCount;
    if (wordCount > maxWords) throw string("Неверное количество аргументов.");
    if (operation == "CLEAR") {
        if (type || wordCount != 0) throw string("Формат: CLEAR");
        deleteData(data);
        cout << "Все структуры очищены." << endl;
        return true;
    }
    if (operation == "CREATE") {
        if (type || wordCount != 2 || words[0].size() != 1 || string("SEATHL").find(words[0]) == string::npos) {
            throw string("Формат: CREATE S|E|A|T|H|L имя");
        }
        type = words[0][0];
        if (onlySets && type != 'E') throw string("--query поддерживает только команды множества.");
        checkName(words[1]);
        if (findData(data, type, words[1])) throw string("Такая структура уже существует.");
        addData(data, type, words[1]);
        cout << "Создана структура " << words[1] << endl;
        return type == 'E';
    }
    if (operation == "COMPARE") {
        if ((type && type != 'H') || wordCount != 1) throw string("Формат: H COMPARE количество");
        compareHashTables(static_cast<int>(readNumber(words[0])));
        return false;
    }
    if (operation == "PRINT") {
        if (wordCount > 1) throw string("Формат: PRINT [имя] или E PRINT имя");
        if (type) {
            printData(getData(data, type, wordCount == 0 ? "default" : words[0], false));
            return false;
        }
        bool found = false;
        for (DataName* current = data; current; current = current->next) {
            if (wordCount && current->name != words[0]) continue;
            printData(current);
            found = true;
        }
        if (!found && wordCount) throw string("Структура не найдена: " + words[0]);
        if (!found) cout << "Структуры не созданы." << endl;
        return false;
    }
    if (!info || (type && type != info->type)) throw string("Неизвестная команда для выбранной структуры.");
    type = info->type;
    bool hasName = wordCount == info->arguments + 1;
    if (!hasName && wordCount != info->arguments) throw string("Неверное количество аргументов.");
    string name = hasName ? words[0] : "default";
    const string* arguments = words + (hasName ? 1 : 0);

    long long numbers[2]{};
    if (type == 'E' || type == 'A' || type == 'T' || type == 'L') {
        for (int i = 0; i < info->arguments; ++i) {
            numbers[i] = readNumber(arguments[i], operation == "ASUM");
        }
    }
    if (operation == "HADD") numbers[1] = readNumber(arguments[1]);
    if (operation == "CAP" && numbers[0] < 0) throw string("Вместимость не может быть отрицательной.");
    if (operation == "METHOD" && arguments[0] != "CHAIN" && arguments[0] != "CUCKOO") {
        throw string("Метод должен быть CHAIN или CUCKOO.");
    }
    DataName* current = getData(data, type, name, info->creates);
    cout << "[" << type << " " << name << "] ";
    if (runOperation(current, operation, arguments, numbers)) cout << "Выполнено." << endl;
    return operation == "SETADD" || operation == "SETDEL";
}

// Каждая запись содержит имя множества, число элементов и сами элементы.
static void loadSets(DataName*& data, const string& fileName) {
    errno = 0;
    ifstream input(fileName);
    if (!input) {
        if (errno == ENOENT) return;
        throw string("Не удалось открыть файл множеств.");
    }

    string header;
    if (!(input >> header) || header != "LR2_SETS") {
        throw string("Неизвестный формат. Укажите новый файл множеств.");
    }
    string name;
    while (input >> name) {
        int count;
        if (!(input >> count) || count < 0 || findData(data, 'E', name)) {
            throw string("Повреждён файл множеств.");
        }
        Set& set = *addData(data, 'E', name)->set;
        for (int i = 0; i < count; ++i) {
            int value;
            if (!(input >> value)) throw string("Повреждён файл множеств.");
            setAdd(set, value, false);
        }
        if (set.size != count) throw string("Повреждён файл множеств.");
    }
    if (!input.eof() || input.bad()) throw string("Не удалось прочитать файл множеств.");
}

// Сначала записываем новый файл, затем заменяем старый.
static void saveSets(DataName* data, const string& fileName) {
    string temporary = fileName + ".tmp";
    ofstream output(temporary);
    if (!output) throw string("Не удалось открыть файл для записи.");
    output << "LR2_SETS\n";
    for (DataName* item = data; item; item = item->next) {
        if (item->type != 'E') continue;
        const Set& set = *item->set;
        output << item->name << ' ' << set.size;
        for (int i = 0; i < set.capacity; ++i) {
            if (!set.keys[i].empty() && set.keys[i] != "#") output << ' ' << set.keys[i];
        }
        output << '\n';
    }
    output.close();
    if (!output || rename(temporary.c_str(), fileName.c_str()) != 0) {
        remove(temporary.c_str());
        throw string("Не удалось сохранить множества.");
    }
}

static void runInteractive(DataName*& data, const string& fileName) {
    cout << "Введите команду. Пример: E1 SETADD set1 5. Для выхода введите EXIT." << endl;
    string command;
    while (cout << "> " && getline(cin, command)) {
        bool changed;
        try {
            if (isExitCommand(command)) break;
            changed = executeCommand(data, command, false);
        } catch (const string& error) {
            cerr << "Ошибка: " << error << endl;
            continue;
        }
        if (changed && !fileName.empty()) saveSets(data, fileName);
    }
}

int main(int argc, char** argv) {
    DataName* data = nullptr;
    string fileName, query;
    bool hasQuery = false;
    int result = 0;
    try {
        for (int i = 1; i < argc; ++i) {
            string argument = argv[i];
            if (argument == "--file" && i + 1 < argc && fileName.empty()) fileName = argv[++i];
            else if (argument == "--query" && i + 1 < argc && !hasQuery) {
                query = argv[++i];
                hasQuery = true;
            } else throw string("Использование: ./lr2 [--file sets.data] [--query 'SETADD set1 5']");
        }
        if (hasQuery && fileName.empty()) throw string("Для --query укажите --file.");
        if (!fileName.empty()) loadSets(data, fileName);

        if (hasQuery) {
            if (executeCommand(data, query, true)) saveSets(data, fileName);
        } else {
            runInteractive(data, fileName);
        }
    } catch (const string& error) {
        cerr << "Ошибка: " << error << endl;
        result = 1;
    } catch (...) {
        cerr << "Ошибка: не удалось завершить операцию." << endl;
        result = 1;
    }
    deleteData(data);
    return result;
}
