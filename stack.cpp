#include "stack.h"
#include <cctype>

// Добавление элемента на вершину стека
void push(Stack& stack, const string& value) {
    StackNode* newNode = new StackNode{value, stack.top}; // Связываем с прежней вершиной
    stack.top = newNode;
}

// Удаление верхнего элемента
void pop(Stack& stack) {
    if (!stack.top) return; // В пустом стеке удалять нечего
    StackNode* node = stack.top;
    stack.top = node->next;
    delete node;
}

// Освобождение всех узлов стека
void clearStack(Stack& stack) {
    // Последовательно снимаем элементы с вершины
    while (stack.top) pop(stack);
}

// Приоритет логической операции
int precedence(const string& operation) {
    // Отрицание выполняется раньше бинарных операций
    if (operation == "!") return 3;
    if (operation == "&") return 2;
    if (operation == "|" || operation == "^") return 1;
    return 0;
}

// Вывод элементов от вершины к основанию
void printStack(const Stack& stack) {
    if (!stack.top) {
        cout << "Стек пуст!" << endl;
        return;
    }
    // При чтении указатель вершины сохраняется
    cout << "Содержимое стека: ";
    for (StackNode* node = stack.top; node; node = node->next) cout << node->value << " ";
    cout << endl;
}

// Переносим верхнюю операцию из стека в постфиксную запись
static void appendTopOperator(Stack& operators, string& result) {
    result += operators.top->value;
    pop(operators);
}

// Переносим операции внутри скобок и снимаем открывающую скобку
static void closeParenthesis(Stack& operators, string& result) {
    while (operators.top && operators.top->value != "(") {
        appendTopOperator(operators, result);
    }
    if (!operators.top) throw string("Лишняя закрывающая скобка.");
    pop(operators);
}

// Сначала переносим операции с более высоким или равным приоритетом
static void pushBinaryOperator(Stack& operators, string& result, const string& token) {
    while (operators.top && operators.top->value != "(" &&
           precedence(operators.top->value) >= precedence(token)) {
        appendTopOperator(operators, result);
    }
    push(operators, token);
}

// Обрабатываем один символ и сообщаем, ожидается ли дальше значение
static bool processInfixToken(Stack& operators, string& result,
                              const string& token, bool needValue) {
    if (token == "0" || token == "1") {
        if (!needValue) throw string("Между числами нужна операция.");
        result += token;
        return false;
    }
    if (token == "(") {
        if (!needValue) throw string("Перед скобкой нужна операция.");
        push(operators, token);
        return true;
    }
    if (token == ")") {
        if (needValue) throw string("Перед закрывающей скобкой нужно значение.");
        closeParenthesis(operators, result);
        return false;
    }
    if (token == "!") {
        if (!needValue) throw string("Отрицание ставится перед значением.");
        push(operators, token);
        return true;
    }
    if (token == "&" || token == "|" || token == "^") {
        if (needValue) throw string("Перед операцией нужно значение.");
        pushBinaryOperator(operators, result, token);
        return true;
    }
    throw string("Недопустимый символ в выражении.");
}

// Завершаем запись после обработки всех символов
static void finishPostfix(Stack& operators, string& result, bool needValue) {
    if (needValue) throw string("Выражение пустое или не закончено.");
    while (operators.top) {
        if (operators.top->value == "(") throw string("Не закрыта скобка.");
        appendTopOperator(operators, result);
    }
}

// Преобразование логического выражения в постфиксную запись
string infixToPostfix(const string& expression) {
    Stack operators{nullptr};
    string result;
    bool needValue = true;
    try {
        for (unsigned char symbol : expression) {
            if (isspace(symbol)) continue;
            string token(1, static_cast<char>(symbol));
            needValue = processInfixToken(operators, result, token, needValue);
        }
        finishPostfix(operators, result, needValue);
    } catch (...) {
        clearStack(operators);
        throw;
    }
    return result;
}

// Снимаем правый операнд и заменяем левый результатом операции
static void applyBinaryOperator(Stack& values, char operation) {
    if (!values.top || !values.top->next) throw string("Недостаточно операндов.");
    bool right = values.top->value == "1";
    pop(values);
    bool left = values.top->value == "1";

    bool result;
    if (operation == '&') result = left && right;
    else if (operation == '|') result = left || right;
    else result = left != right;
    values.top->value = result ? "1" : "0";
}

// Кладём число в стек или применяем операцию к его вершине
static void processPostfixToken(Stack& values, char symbol) {
    if (symbol == '0' || symbol == '1') {
        push(values, string(1, symbol));
    } else if (symbol == '!') {
        if (!values.top) throw string("Недостаточно операндов.");
        values.top->value = values.top->value == "1" ? "0" : "1";
    } else if (symbol == '&' || symbol == '|' || symbol == '^') {
        applyBinaryOperator(values, symbol);
    } else {
        throw string("Недопустимая постфиксная запись.");
    }
}

// Вычисление выражения в постфиксной записи
string evaluatePostfix(const string& expression) {
    Stack values{nullptr};
    try {
        for (char symbol : expression) {
            processPostfixToken(values, symbol);
        }
        if (!values.top || values.top->next) throw string("Некорректное выражение.");
        string result = values.top->value;
        clearStack(values);
        return result;
    } catch (...) {
        clearStack(values);
        throw;
    }
}

// Полное вычисление логического выражения
string LogicalPostfix(const string& expression) {
    // Сначала меняем форму записи, затем выполняем операции
    return evaluatePostfix(infixToPostfix(expression));
}
