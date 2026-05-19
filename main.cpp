#include <iostream>
#include "Array.h"
#include "Money.h"

using namespace std;

int main() {
    cout << "--- Демонстрація роботи класів Array та Money ---\n\n";

    Money m1; 
    Money m2(4, 5); 
    
    cout << "Створено m1 (за замовчуванням): " << m1 << endl;
    cout << "Створено m2 (4 цифри, всі '5'): " << m2 << endl;

    cout << "\nЗміна значення m1..." << endl;
    m1.setDigit(0, 9); 
    m1.setDigit(1, 9); 
    m1.setDigit(2, 9); 
    m1.setDigit(3, 1); 
    cout << "m1 після setDigit (має бути 19.99): " << m1 << endl;
    cout << "Цифра розряду десятків гривень об'єкта m1 (індекс 3): " << m1[3] << endl;

    Money m3;
    cout << "\nВведіть суму m3 (у форматі ГРН.КОП, наприклад 150.25): ";
    cin >> m3;
    cout << "Ви ввели: " << m3 << endl;

    Money sum = m1 + m3;
    cout << "\nСума (m1 + m3) = " << sum << endl;

    if (sum < m2) {
        cout << sum << " менше ніж " << m2 << endl;
    } else {
        Money diff = sum - m2;
        cout << "Різниця (sum - m2) = " << diff << endl;
    }

    m1 += m2;
    cout << "m1 після (m1 += m2) = " << m1 << endl;

    cout << "\n--- Робота з масивами об'єктів ---" << endl;
    
    Money arrStatic[3];
    arrStatic[0].setDigit(0, 1); 
    arrStatic[1].setDigit(1, 5); 
    arrStatic[2].setDigit(2, 2); 
    cout << "Статичний масив: " << arrStatic[0] << ", " << arrStatic[1] << ", " << arrStatic[2] << endl;

    Money* dynArray = new Money[2];
    dynArray[0] = m1; 
    dynArray[1] = m2;
    cout << "Динамічний масив: [0] = " << dynArray[0] << ", [1] = " << dynArray[1] << endl;
    
    delete[] dynArray;

    cout << "\n--- Перевірка захисту від некоректних даних ---" << endl;
    cout << "Спроба записати некоректну цифру (наприклад, 15) в m1..." << endl;

    return 0;
}