#pragma once

#include <iostream>
#include <string>
using namespace std;

// Узел двоичного дерева
struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
};

// Функции работы с деревом
TreeNode* createNode(int value);
TreeNode* addNode(TreeNode* root, int value);
void snakeOrderTraversal(TreeNode* root);
void freeTree(TreeNode* root);

