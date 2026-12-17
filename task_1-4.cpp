#include <iostream>
#include <limits>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif
using namespace std;

int readInt(const char* prompt,
            int minValue = numeric_limits<int>::min(),
            int maxValue = numeric_limits<int>::max())
{
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue)
            return value;
        if (cin.eof())
            exit(0);
        cout << "Ошибка ввода, повторите.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int* createArray(const char* name, int& size)
{
    cout << "Размер массива " << name;
    size = readInt(": ", 1, 10000);
    int* arr = new int[size];
    cout << "Введите " << size << " элементов:\n";
    for (int i = 0; i < size; i++)
        arr[i] = readInt("");
    return arr;
}

void printArray(const char* title, const int* arr, int size)
{
    cout << title << " (размер " << size << "): ";
    for (int i = 0; i < size; i++)
        cout << arr[i] << ' ';
    cout << '\n';
}

bool contains(const int* arr, int size, int value)
{
    for (int i = 0; i < size; i++)
        if (arr[i] == value)
            return true;
    return false;
}

void addUnique(const int* from, int fromSize,
               const int* exclude, int excludeSize,
               int* result, int& count)
{
    for (int i = 0; i < fromSize; i++)
        if (!contains(exclude, excludeSize, from[i]) &&
            !contains(result, count, from[i]))
            result[count++] = from[i];
}

int* copyArray(const int* source, int size)
{
    int* result = new int[size];
    for (int i = 0; i < size; i++)
        result[i] = source[i];
    return result;
}

// Задания 1-3
void twoArraysTask(int task)
{
    int m, n;
    int* a = createArray("A", m);
    int* b = createArray("B", n);

    int* temp = new int[m + n];
    int count = 0;

    if (task == 1) {
        addUnique(a, m, b, n, temp, count);
    }
    else if (task == 2) {
        addUnique(a, m, b, n, temp, count);
        addUnique(b, n, a, m, temp, count);
    }
    else {
        for (int i = 0; i < m; i++) temp[count++] = a[i];
        for (int i = 0; i < n; i++) temp[count++] = b[i];
    }

    int* c = copyArray(temp, count);
    printArray("Результат", c, count);

    delete[] a;
    delete[] b;
    delete[] temp;
    delete[] c;
}

// Задание 4: удаляет чётные (removeEven == true) или нечётные значения
void removeByParity(int*& arr, int& size, bool removeEven)
{
    int* temp = new int[size];
    int count = 0;
    for (int i = 0; i < size; i++)
        if ((arr[i] % 2 == 0) != removeEven)
            temp[count++] = arr[i];

    delete[] arr;
    arr = copyArray(temp, count);
    size = count;
    delete[] temp;
}

void task4()
{
    int m;
    int* a = createArray("A", m);
    int choice = readInt("Что удалить? 1 - чётные, 2 - нечётные: ", 1, 2);
    removeByParity(a, m, choice == 1);
    printArray("Результат", a, m);
    delete[] a;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int task;
    do {
        cout << "\n=== Домашнее задание ===\n"
             << "1 - Элементы A, которых нет в B\n"
             << "2 - Необщие элементы A и B\n"
             << "3 - Объединить все элементы A и B\n"
             << "4 - Удалить чётные или нечётные\n"
             << "0 - Выход\n";
        task = readInt("Ваш выбор: ", 0, 4);

        if (task >= 1 && task <= 3)
            twoArraysTask(task);
        else if (task == 4)
            task4();
    } while (task != 0);

    return 0;
}
