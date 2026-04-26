#include <iostream>
#include <fstream>
#include <Windows.h>
using namespace std;

typedef int Info;
struct Elem {
    Elem* link;
    Info info;
};

void push(Elem*& top, int value) {
    Elem* tmp = new Elem;
    tmp->info = value;
    tmp->link = top;
    top = tmp;
}

bool buildStackFromFile(Elem*& top, const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    int value;
    while (file >> value) {
        if (value > 0) {
            push(top, value);
        }
    }
    file.close();
    return true;
}

void printStack(Elem* curr) {
    if (curr == NULL) {
        cout << "Стек порожній." << endl;
        return;
    }
    while (curr != NULL) {
        cout << curr->info << " ";
        curr = curr->link;
    }
    cout << endl;
}

void printReverseWithCondition(Elem* curr, int k) {
    if (curr == NULL) {
        return;
    }
    printReverseWithCondition(curr->link, k);
    if (k != 0 && curr->info % k != 0) {
        cout << curr->info << " ";
    }
}

void deleteStack(Elem*& top) {
    while (top != NULL) {
        Elem* tmp = top;
        top = top->link;
        delete tmp;
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Elem* top = NULL;
    int k;

    // Замінено назву файлу на Text.txt
    if (!buildStackFromFile(top, "Text.txt")) {
        cout << "Помилка: Не вдалося відкрити файл Text.txt!" << endl;
        return 1;
    }

    cout << "Створений стек (від вершини до дна):" << endl;
    printStack(top);

    cout << "\nВведіть число для перевірки кратності: ";
    cin >> k;

    if (k == 0) {
        cout << "Ділення на нуль неможливе!" << endl;
    }
    else {
        cout << "Стек у зворотному порядку (пропускаючи числа, кратні " << k << "):" << endl;
        printReverseWithCondition(top, k);
        cout << endl;
    }

    deleteStack(top);

    return 0;
}