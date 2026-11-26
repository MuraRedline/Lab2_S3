#pragma once

#include <iostream>
#include <string>
using namespace std;

// Узел стека
struct StackNode {
    string value;
    StackNode* next;
};

// Стек
struct Stack {
    StackNode* top;
};

// Функции для работы со стеком
void push(Stack& stack, const string& value);
void pop(Stack& stack);
void clearStack(Stack& stack);
void printStack(const Stack& stack);

// Логические операции
int precedence(const string& op);
string infixToPostfix(const string& expression);
string evaluatePostfix(const string& expression);
string LogicalPostfix(const string& expression);

