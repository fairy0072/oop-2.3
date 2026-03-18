#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class Money
{
private:
    // 15 полів для номіналів (кількість кожної купюри/монети)
    unsigned int b500, b200, b100, b50, b20, b10, b5, b2, b1;
    unsigned int c50, c25, c10, c5, c2, c1;

    // Приватні методи для внутрішніх розрахунків
    double getTotal() const;
    void distribute(double totalAmount);

public:
    // Конструктори
    Money(); // Без аргументів
    Money(unsigned int _b500, unsigned int _b200, unsigned int _b100, unsigned int _b50,
        unsigned int _b20, unsigned int _b10, unsigned int _b5, unsigned int _b2, unsigned int _b1,
        unsigned int _c50, unsigned int _c25, unsigned int _c10, unsigned int _c5,
        unsigned int _c2, unsigned int _c1);
    Money(const Money& other); // Копіювання

    // Методи доступу (Get/Set)
    unsigned int GetB500() const { return b500; }
    void SetB500(unsigned int value) { b500 = value; }
    // (Інші сетери та гетери реалізуються аналогічно за потреби)

    // Методи з лабораторної 1.3
    void Init(unsigned int _b500, unsigned int _b200, unsigned int _b100, unsigned int _b50,
        unsigned int _b20, unsigned int _b10, unsigned int _b5, unsigned int _b2, unsigned int _b1,
        unsigned int _c50, unsigned int _c25, unsigned int _c10, unsigned int _c5,
        unsigned int _c2, unsigned int _c1);
    void Read();
    void Display() const;
    string toString() const;

    // Перевантаження операторів (Методи класу)
    Money& operator =(const Money& other);
    operator string() const;

    // Інкремент/декремент
    Money& operator ++();    // Префіксний (міняє копійку)
    Money operator ++(int);  // Постфіксний (міняє гривню)
    Money& operator --();
    Money operator --(int);

    // Дружні функції (Бінарні операції)
    friend Money operator +(const Money& m1, const Money& m2);
    friend Money operator -(const Money& m1, const Money& m2);
    friend Money operator *(const Money& m, double factor);
    friend ostream& operator <<(ostream& out, const Money& m);
    friend istream& operator >>(istream& in, Money& m);
};