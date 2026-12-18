#include <iostream>
#include <limits>
#include <string>
using namespace std;

const int N = 50; // максимальний розмір масиву

// Введення коректного цілого числа
int input_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Будь ласка, введіть ціле число!" << endl;
        } else {
            return value;
        }
    }
}

// Введення розміру масиву в межах від 2 до N
int input_size() {
    int value;
    while (true) {
        value = input_int("Кількість елементів (2.." + to_string(N) + "): ");
        if (value >= 2 && value <= N) {
            return value;
        }
        cout << "Помилка! Розмір має бути від 2 до " << N << "!" << endl;
    }
}

// Введення масиву цілих чисел
void input_array(int arr[N], int &n) {
    n = input_size();
    for (int i = 0; i < n; i++) {
        arr[i] = input_int("Елемент " + to_string(i + 1) + ": ");
    }
}

// Введення масиву без однакових елементів (за умовою Array24)
void input_unique_array(int arr[N], int &n) {
    n = input_size();
    for (int i = 0; i < n; i++) {
        bool ok = false;
        while (!ok) {
            arr[i] = input_int("Елемент " + to_string(i + 1) + ": ");
            ok = true;
            // перевірка, що таке число вже не вводилось
            for (int j = 0; j < i; j++) {
                if (arr[j] == arr[i]) {
                    cout << "Помилка! Такий елемент вже є, елементи не повинні повторюватись!" << endl;
                    ok = false;
                    break;
                }
            }
        }
    }
}

// Виведення масиву в рядок
void output_array(const int arr[N], const int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Перевірка, чи утворюють елементи арифметичну прогресію.
// Повертає різницю прогресії, або 0, якщо не утворюють
int check_progression(const int arr[N], const int n) {
    int d = arr[1] - arr[0]; // різниця між першими двома елементами
    for (int i = 2; i < n; i++) {
        if (arr[i] - arr[i - 1] != d) {
            return 0; // закономірність порушена
        }
    }
    return d;
}

// Обернення порядку елементів масиву (без допоміжного масиву)
void reverse_array(int arr[N], const int n) {
    for (int i = 0; i < n / 2; i++) {
        int tmp = arr[i];          // обмін i-го елемента
        arr[i] = arr[n - 1 - i];   // з симетричним йому
        arr[n - 1 - i] = tmp;
    }
}

// Array24. Дан цілочисельний масив розміру N, що не містить однакових чисел.
// Перевірити, чи утворюють його елементи арифметичну прогресію.
// Якщо утворюють, вивести різницю, якщо ні - вивести 0.
void task1() {
    int arr[N];
    int n;
    input_unique_array(arr, n);
    cout << "Масив: " << endl;
    output_array(arr, n);
    int d = check_progression(arr, n);
    cout << "Результат: " << d << endl;
}

// Array71. Дан масив розміру N. Поміняти порядок його елементів на зворотний.
void task2() {
    int arr[N];
    int n;
    input_array(arr, n);
    cout << "Заданий масив: " << endl;
    output_array(arr, n);
    reverse_array(arr, n);
    cout << "Змінений масив: " << endl;
    output_array(arr, n);
}

int main() {
    int choice;
    do {
        cout << endl << "Меню" << endl;
        cout << "1 - Завдання 1 (Array24)" << endl;
        cout << "2 - Завдання 2 (Array71)" << endl;
        cout << "0 - Вихід" << endl;
        choice = input_int("Ваш вибір: ");
        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 0: cout << "Кінець роботи." << endl; break;
            default: cout << "Невірний пункт меню!" << endl;
        }
    } while (choice != 0);
    return 0;
}