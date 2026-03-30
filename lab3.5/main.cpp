#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

// Інформаційне поле: координати матеріальної точки (вважаємо масу точок рівною)
struct Point {
    double x;
    double y;
};

// Структура елементу списку-стеку
struct Node {
    Point data;
    Node* next;
};

// Функція: додає елемент на вершину стеку
void push(Node*& top, Point p) {
    Node* newNode = new Node;
    newNode->data = p;
    newNode->next = top;
    top = newNode;
}

// Функція знімає елемент з вершини стеку та повертає його
// Повертає true, якщо елемент знято, і false, якщо стек порожній
bool pop(Node*& top, Point& p) {
    if (top == nullptr) {
        return false;
    }
    p = top->data;
    Node* temp = top;
    top = top->next;
    delete temp;
    return true;
}

// Функція: формує стек, зчитуючи координати з текстового файлу
bool readPointsFromFile(const string& filename, Node*& top) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    Point p;
    // Зчитуємо пари координат до кінця файлу
    while (file >> p.x >> p.y) {
        push(top, p);
    }

    file.close();
    return true;
}

// Функція: виводить вміст стеку на екран
// Використовується тимчасовий стек для збереження первинного стеку
void printStack(Node*& top) {
    Node* tempStack = nullptr;
    Point p;

    cout << "Вміст стеку (від вершини до дна):" << endl;

    // Переносимо елементи у тимчасовий стек з виведенням на екран
    while (pop(top, p)) {
        cout << "X: " << p.x << ", Y: " << p.y << endl;
        push(tempStack, p);
    }

    // Відновлюємо початковий стек
    while (pop(tempStack, p)) {
        push(top, p);
    }
}

// Функція: обчислює центр мас матеріальних точок
// Результат повертається через вихідний параметр (center).
bool calculateCenterOfMass(Node*& top, Point& center) {
    if (top == nullptr) {
        return false;
    }

    double sumX = 0.0;
    double sumY = 0.0;
    int count = 0;

    Node* tempStack = nullptr;
    Point p;

    // Знімаємо елементи для розрахунку та зберігаємо у тимчасовий стек
    while (pop(top, p)) {
        sumX += p.x;
        sumY += p.y;
        count++;
        push(tempStack, p);
    }

    // Відновлюємо стек
    while (pop(tempStack, p)) {
        push(top, p);
    }

    // Розрахунок центру мас
    center.x = sumX / count;
    center.y = sumY / count;

    return true;
}

// Функція: очищує пам'ять (видаляє стек)
void clearStack(Node*& top) {
    Point p;
    while (pop(top, p)) {
        //  знімаємо всі елементи, поки стек не стане порожнім
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Node* stackTop = nullptr;
    string filename = "points.txt";

    if (!readPointsFromFile(filename, stackTop)) {
        cout << "Помилка: Не вдалося відкрити файл '" << filename << "'!" << endl;
        cout << "Створіть файл '" << filename << "' поруч із програмою та запишіть туди координати (наприклад: 1.0 2.5)." << endl;
        return 1;
    }

    printStack(stackTop);
    cout << "-----------------------" << endl;

    Point centerOfMass;
    if (calculateCenterOfMass(stackTop, centerOfMass)) {
        cout << "Координати центру мас:" << endl;
        cout << "X_c = " << centerOfMass.x << endl;
        cout << "Y_c = " << centerOfMass.y << endl;
    }
    else {
        cout << "Стек порожній. Розрахунок неможливий." << endl;
    }

    clearStack(stackTop);

    return 0;
}