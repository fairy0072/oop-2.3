#include <iostream>
#include <windows.h> // Для підтримки укр. мови в консолі Windows
#include "Money.h"

using namespace std;

// Структура для перевірки розміру з упакуванням
#pragma pack(push, 1)
struct MoneyPacked {
    unsigned int b[9];
    unsigned int c[6];
};
#pragma pack(pop)

int main() {
    // Налаштування української мови для консолі
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "--- Демонстрація створення об'єктів ---" << endl;
    Money m1; // Без аргументів
    Money m2(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); // 100 грн
    Money m3(m2); // Конструктор копіювання

    cout << "m1 (за замовчуванням): " << m1 << " грн" << endl;
    cout << "m2 (ініціалізація 100 грн): " << m2 << " грн" << endl;
    cout << "m3 (копія m2): " << m3 << " грн" << endl;

    cout << "\n--- Введення масиву об'єктів ---" << endl;
    Money гаманець[2];
    for (int i = 0; i < 2; i++) {
        cout << "Об'єкт [" << i << "]:" << endl;
        cin >> гаманець[i];
    }

    cout << "\n--- Перевірка операцій ---" << endl;
    cout << "Додавання: " << гаманець[0] << " + " << гаманець[1] << " = " << (гаманець[0] + гаманець[1]) << endl;
    cout << "Множення першого на 2.5: " << гаманець[0] * 2.5 << endl;

    cout << "\n--- Перевірка інкременту ---" << endl;
    cout << "Поточне m2: " << m2 << endl;
    cout << "++m2 (префікс, +1 коп): " << ++m2 << endl;
    cout << "m2++ (постфікс, +1 грн): " << m2++ << " (значення після: " << m2 << ")" << endl;

    cout << "\n--- Розмір класу ---" << endl;
    cout << "Розмір Money без pack: " << sizeof(Money) << " байт" << endl;
    cout << "Розмір Money з pack(1): " << sizeof(MoneyPacked) << " байт" << endl;

    system("pause");
    return 0;
}