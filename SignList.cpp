#include "SignList.h"
#include "Exceptions.h"

SignList::SignList() : items(nullptr), count(0), capacity(0) {
    std::cout << "[SignList] вызван конструктор без параметров\n";
}

SignList::SignList(const SignList& other) : items(nullptr), count(0), capacity(0) {
    std::cout << "[SignList] вызван конструктор копирования\n";
    copyFrom(other);
}

SignList::~SignList() {
    std::cout << "[SignList] вызван деструктор (записей: " << count << ")\n";
    clearItems();
}

SignList& SignList::operator=(const SignList& other) {
    if (this != &other) {
        clearItems();
        copyFrom(other);
    }
    return *this;
}

void SignList::clearItems() {
    for (int i = 0; i < count; i++) delete items[i];
    delete[] items;
    items = nullptr;
    count = 0;
    capacity = 0;
}

void SignList::copyFrom(const SignList& other) {
    if (other.count == 0) return;
    items = new SIGN*[other.count];
    capacity = other.count;
    for (int i = 0; i < other.count; i++) {
        items[i] = new SIGN(*other.items[i]);
        count++;
    }
}

void SignList::grow() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    SIGN** newItems = new SIGN*[newCapacity];
    for (int i = 0; i < count; i++) newItems[i] = items[i];
    delete[] items;
    items = newItems;
    capacity = newCapacity;
}

int SignList::getCount() const { return count; }
int SignList::getCapacity() const { return capacity; }

void SignList::add(const SIGN& s) {
    if (count == capacity) grow();
    SIGN* p = new SIGN(s);
    int pos = count;
    while (pos > 0 && *p < *items[pos - 1]) {   // ищем место, сдвигая записи вправо
        items[pos] = items[pos - 1];
        pos--;
    }
    items[pos] = p;
    count++;
}

SignList& SignList::operator+=(const SIGN& s) {
    add(s);
    return *this;
}

void SignList::remove(int index) {
    if (index < 0 || index >= count)
        throw IndexException("Записи с таким номером нет в списке.");
    delete items[index];
    for (int i = index; i < count - 1; i++) items[i] = items[i + 1];
    count--;
}

const SIGN& SignList::operator[](int index) const {
    if (index < 0 || index >= count)
        throw IndexException("Индекс выходит за границы списка.");
    return *items[index];
}

int SignList::printByMonth(std::ostream& os, int month) const {
    if (month < 1 || month > 12)
        throw DateException("Некорректный месяц (допустимо 1..12).");
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (items[i]->getMonth() == month) {
            os << "  " << *items[i] << '\n';
            found++;
        }
    }
    return found;
}

std::ostream& operator<<(std::ostream& os, const SignList& list) {
    if (list.count == 0) {
        os << "Список пуст.\n";
        return os;
    }
    for (int i = 0; i < list.count; i++)
        os << (i + 1) << ". " << *list.items[i] << '\n';
    return os;
}
