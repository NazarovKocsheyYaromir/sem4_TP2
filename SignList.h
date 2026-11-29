#ifndef SIGNLIST_H
#define SIGNLIST_H

#include <iostream>
#include "SIGN.h"

// Динамический список объектов SIGN. Число записей заранее неизвестно:
// массив указателей расширяется автоматически. Записи всегда
// упорядочены по знакам зодиака (вставка в нужную позицию).
class SignList {
private:
    SIGN** items;
    int count;
    int capacity;

    void grow();
    void clearItems();
    void copyFrom(const SignList& other);

public:
    SignList();
    SignList(const SignList& other);
    ~SignList();
    SignList& operator=(const SignList& other);

    int getCount() const;
    int getCapacity() const;

    void add(const SIGN& s);                     // добавление с сохранением порядка
    SignList& operator+=(const SIGN& s);         // то же через оператор
    void remove(int index);                      // удаление по индексу (с 0)
    const SIGN& operator[](int index) const;     // доступ с проверкой границ

    // Вывод людей, родившихся в заданном месяце. Возвращает их количество.
    int printByMonth(std::ostream& os, int month) const;

    friend std::ostream& operator<<(std::ostream& os, const SignList& list);
};

#endif
