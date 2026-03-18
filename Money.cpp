#include "Money.h"
#include <cmath>

using namespace std;

// Рахуємо загальну суму в гривнях
double Money::getTotal() const {
    return b500 * 500.0 + b200 * 200.0 + b100 * 100.0 + b50 * 50.0 + b20 * 20.0 +
        b10 * 10.0 + b5 * 5.0 + b2 * 2.0 + b1 * 1.0 +
        c50 * 0.5 + c25 * 0.25 + c10 * 0.1 + c5 * 0.05 + c2 * 0.02 + c1 * 0.01;
}

// Розподіляємо суму по номіналах (жадібний алгоритм)
void Money::distribute(double totalAmount) {
    if (totalAmount < 0) totalAmount = 0;
    long long k = round(totalAmount * 100.0);

    b500 = k / 50000; k %= 50000;
    b200 = k / 20000; k %= 20000;
    b100 = k / 10000; k %= 10000;
    b50 = k / 5000; k %= 5000;
    b20 = k / 2000; k %= 2000;
    b10 = k / 1000; k %= 1000;
    b5 = k / 500; k %= 500;
    b2 = k / 200; k %= 200;
    b1 = k / 100; k %= 100;
    c50 = k / 50; k %= 50;
    c25 = k / 25; k %= 25;
    c10 = k / 10; k %= 10;
    c5 = k / 5; k %= 5;
    c2 = k / 2; k %= 2;
    c1 = k;
}

// Конструктори
Money::Money() { distribute(0); }

Money::Money(unsigned int _b500, unsigned int _b200, unsigned int _b100, unsigned int _b50,
    unsigned int _b20, unsigned int _b10, unsigned int _b5, unsigned int _b2, unsigned int _b1,
    unsigned int _c50, unsigned int _c25, unsigned int _c10, unsigned int _c5,
    unsigned int _c2, unsigned int _c1) {
    Init(_b500, _b200, _b100, _b50, _b20, _b10, _b5, _b2, _b1, _c50, _c25, _c10, _c5, _c2, _c1);
}

Money::Money(const Money& other) { *this = other; }

// Реалізація методів ЛР 1.3
void Money::Init(unsigned int _b500, unsigned int _b200, unsigned int _b100, unsigned int _b50,
    unsigned int _b20, unsigned int _b10, unsigned int _b5, unsigned int _b2, unsigned int _b1,
    unsigned int _c50, unsigned int _c25, unsigned int _c10, unsigned int _c5,
    unsigned int _c2, unsigned int _c1) {
    b500 = _b500; b200 = _b200; b100 = _b100; b50 = _b50; b20 = _b20;
    b10 = _b10; b5 = _b5; b2 = _b2; b1 = _b1;
    c50 = _c50; c25 = _c25; c10 = _c10; c5 = _c5; c2 = _c2; c1 = _c1;
}

void Money::Read() { cin >> *this; }
void Money::Display() const { cout << *this << endl; }

string Money::toString() const {
    long long k = round(getTotal() * 100);
    stringstream ss;
    ss << k / 100 << "," << setfill('0') << setw(2) << k % 100;
    return ss.str();
}

// Оператори
Money& Money::operator =(const Money& other) {
    if (this != &other) {
        Init(other.b500, other.b200, other.b100, other.b50, other.b20, other.b10,
            other.b5, other.b2, other.b1, other.c50, other.c25, other.c10, other.c5, other.c2, other.c1);
    }
    return *this;
}

Money::operator string() const { return toString(); }

// Інкременти/декременти
Money& Money::operator ++() { distribute(getTotal() + 0.01); return *this; }
Money Money::operator ++(int) { Money t = *this; distribute(getTotal() + 1.0); return t; }
Money& Money::operator --() { distribute(getTotal() - 0.01); return *this; }
Money Money::operator --(int) { Money t = *this; distribute(getTotal() - 1.0); return t; }

// Арифметика
Money operator +(const Money& m1, const Money& m2) {
    Money r; r.distribute(m1.getTotal() + m2.getTotal()); return r;
}
Money operator -(const Money& m1, const Money& m2) {
    Money r; r.distribute(m1.getTotal() - m2.getTotal()); return r;
}
Money operator *(const Money& m, double factor) {
    Money r; r.distribute(m.getTotal() * factor); return r;
}

// Ввід/Вивід
ostream& operator <<(ostream& out, const Money& m) {
    out << m.toString();
    return out;
}

istream& operator >>(istream& in, Money& m) {
    cout << "Купюри (500 200 100 50 20 10 5 2 1): ";
    in >> m.b500 >> m.b200 >> m.b100 >> m.b50 >> m.b20 >> m.b10 >> m.b5 >> m.b2 >> m.b1;
    cout << "Монети (50 25 10 5 2 1): ";
    in >> m.c50 >> m.c25 >> m.c10 >> m.c5 >> m.c2 >> m.c1;
    return in;
}