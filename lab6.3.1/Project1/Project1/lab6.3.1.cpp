#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// *** ВИПРАВЛЕННЯ ДЛЯ КИРИЛИЦІ В КОНСОЛІ WINDOWS ***
#ifdef _WIN32
#include <windows.h>
void setConsoleEncoding() {
    // Встановлюємо кодування консолі на UTF-8
    SetConsoleOutputCP(CP_UTF8);
    // Встановлюємо локаль C++ для коректного виведення
    std::setlocale(LC_ALL, "uk_UA.UTF-8");
}
#else
void setConsoleEncoding() {
    // Для Linux/macOS, де UTF-8 зазвичай працює за замовчуванням
    std::setlocale(LC_ALL, "uk_UA.UTF-8");
}
#endif

int* createArray(int size) {
    if (size <= 0) return nullptr;
    int* arr = new int[size];
    std::srand(std::time(0));
    for (int i = 0; i < size; ++i) {
        arr[i] = (std::rand() % 100) + 1; // Заповнення числами від 1 до 100
    }
    return arr;
}

// Функція для виведення масиву (форматне виведення)
void printArray(const int* arr, int size) {
    if (arr == nullptr || size <= 0) {
        std::cout << "[EMPTY]";
        return;
    }
    std::cout << "[";
    for (int i = 0; i < size; ++i) {
        std::cout << std::setw(4) << arr[i]; // Формат: 4 символи на число
        if (i < size - 1) {
            std::cout << " | ";
        }
    }
    std::cout << "]";
}

// ОСНОВНЕ ЗАВДАННЯ: Обчислення суми елементів масиву (ІТЕРАЦІЙНИЙ)
long long calculateArraySum(const int* arr, int size) {
    long long sum = 0;
    if (arr != nullptr) {
        for (int i = 0; i < size; ++i) {
            sum += arr[i];
        }
    }
    return sum; // Повертає результат
}

// --- Шаблони Функцій (Ітераційний Спосіб) ---

// Шаблон функції для обчислення суми (Універсальний алгоритм)
template <typename T>
T calculateArraySumTemplate(const T* arr, int size) {
    T sum = T();
    if (arr != nullptr) {
        for (int i = 0; i < size; ++i) {
            sum += arr[i];
        }
    }
    return sum;
}

// Шаблон функції для виведення масиву
template <typename T>
void printArrayTemplate(const T* arr, int size) {
    if (arr == nullptr || size <= 0) {
        std::cout << "[EMPTY]";
        return;
    }
    std::cout << "[";
    for (int i = 0; i < size; ++i) {
        std::cout << std::fixed << std::setprecision(2) << std::setw(6) << arr[i];
        if (i < size - 1) {
            std::cout << " | ";
        }
    }
    std::cout << "]";
}

// --- Головна Функція для Демонстрації Ітераційного Способу ---
int main() {
    // *** ВИКЛИК ФУНКЦІЇ ДЛЯ ВИПРАВЛЕННЯ КОДУВАННЯ ***
    setConsoleEncoding();
    // *************************************************

    std::cout << "========================================================\n";
    std::cout << "           1. ІТЕРАЦІЙНИЙ СПОСІБ\n";
    std::cout << "========================================================\n\n";

    // --- Демонстрація Звичайних Функцій (int) ---
    std::cout << "--- 1.1. Звичайні Функції ---\n";
    const int sizeInt = 5;
    int* intArray = createArray(sizeInt); // Сформувати масив

    std::cout << "Масив int: ";
    printArray(intArray, sizeInt); // Вивести масив
    std::cout << "\n";

    long long sumInt = calculateArraySum(intArray, sizeInt); // Обчислити суму
    std::cout << "Сума елементів: " << sumInt << "\n\n"; // Вивести результат

    delete[] intArray;

    // --- Демонстрація Шаблонів Функцій (double) ---
    std::cout << "--- 1.2. Шаблони Функцій ---\n";
    const int sizeDouble = 4;
    double doubleArray[] = { 10.5, 20.75, 30.1, 40.0 }; // Сформувати масив

    std::cout << "Масив double: ";
    printArrayTemplate(doubleArray, sizeDouble); // Вивести масив
    std::cout << "\n";

    double sumDouble = calculateArraySumTemplate(doubleArray, sizeDouble); // Обчислити суму
    std::cout << "Сума елементів: " << std::fixed << std::setprecision(2) << sumDouble << "\n"; // Вивести результат

    return 0;
}