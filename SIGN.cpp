#include "SIGN.h"
#include "Exceptions.h"
#include "StrUtil.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>

int SIGN::nextId = 1;

// Знаки зодиака в традиционном порядке (с Овна)
static const char* const ZODIAC_NAMES[SIGN::ZODIAC_COUNT] = {
    "Овен", "Телец", "Близнецы", "Рак", "Лев", "Дева",
    "Весы", "Скорпион", "Стрелец", "Козерог", "Водолей", "Рыбы"
};

// --------------------------- служебные функции ---------------------------

// Проверка соответствия знака зодиака дате рождения
static void checkZodiacMatchesDate(int zodiacIndex, int day, int month) {
    int expected = SIGN::zodiacByDate(day, month);
    if (zodiacIndex != expected) {
        char msg[200];
        std::snprintf(msg, sizeof(msg),
                      "Знак зодиака не соответствует дате рождения (по дате: %s, введено: %s).",
                      ZODIAC_NAMES[expected], ZODIAC_NAMES[zodiacIndex]);
        throw SignException(msg);
    }
}


void SIGN::checkText(const char* s, const char* what) {
    if (s == nullptr || s[0] == '\0') {
        char msg[128];
        std::snprintf(msg, sizeof(msg), "%s не может быть пустой строкой.", what);
        throw InputException(msg);
    }
}

void SIGN::checkZodiac(int index) {
    if (index < 0 || index >= ZODIAC_COUNT)
        throw SignException("Некорректный знак зодиака: допустимые номера 1..12.");
}

const char* SIGN::zodiacName(int index) {
    checkZodiac(index);
    return ZODIAC_NAMES[index];
}

int SIGN::zodiacByDate(int day, int month) {
    // Знак, который начинается в данном месяце, и день начала
    static const int startSign[12] = {10, 11, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    static const int startDay[12]  = {20, 19, 21, 20, 21, 21, 23, 23, 23, 23, 22, 22};
    if (month < 1 || month > 12) throw DateException("Некорректный месяц (допустимо 1..12).");
    if (day >= startDay[month - 1]) return startSign[month - 1];
    return (startSign[month - 1] + 11) % 12;  // предыдущий знак
}

void SIGN::checkDate(int day, int month, int year) {
    if (year < MIN_YEAR || year > MAX_YEAR)
        throw DateException("Некорректный год (допустимо 1900..2100).");
    if (month < 1 || month > 12)
        throw DateException("Некорректный месяц (допустимо 1..12).");
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[month - 1];
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (month == 2 && leap) maxDay = 29;
    if (day < 1 || day > maxDay)
        throw DateException("Некорректный день для указанного месяца.");
}

// ------------------------------ конструкторы -----------------------------

SIGN::SIGN()
    : surname(copyString("")), name(copyString("")), zodiac(NOT_SET), id(nextId++) {
    birth[0] = birth[1] = birth[2] = 0;
    std::cout << "[SIGN #" << id << "] вызван конструктор без параметров\n";
}

SIGN::SIGN(const char* sur, const char* nm, int zodiacIndex, int day, int month, int year)
    : surname(nullptr), name(nullptr), zodiac(NOT_SET), id(nextId++) {
    // Сначала проверки (чтобы при исключении не было утечки памяти)
    checkText(sur, "Фамилия");
    checkText(nm, "Имя");
    checkZodiac(zodiacIndex);
    checkDate(day, month, year);
    checkZodiacMatchesDate(zodiacIndex, day, month);
    surname = copyString(sur);
    name = copyString(nm);
    zodiac = zodiacIndex;
    birth[0] = day; birth[1] = month; birth[2] = year;
    std::cout << "[SIGN #" << id << "] вызван конструктор с параметрами ("
              << surname << " " << name << ")\n";
}

SIGN::SIGN(const SIGN& other)
    : surname(copyString(other.surname)), name(copyString(other.name)),
      zodiac(other.zodiac), id(nextId++) {
    birth[0] = other.birth[0]; birth[1] = other.birth[1]; birth[2] = other.birth[2];
    std::cout << "[SIGN #" << id << "] вызван конструктор копирования (копия объекта #"
              << other.id << ")\n";
}

SIGN::~SIGN() {
    std::cout << "[SIGN #" << id << "] вызван деструктор (" << surname << " " << name << ")\n";
    delete[] surname;
    delete[] name;
}

SIGN& SIGN::operator=(const SIGN& other) {
    if (this != &other) {
        char* newSur = copyString(other.surname);
        char* newName = copyString(other.name);
        delete[] surname;
        delete[] name;
        surname = newSur;
        name = newName;
        zodiac = other.zodiac;
        birth[0] = other.birth[0]; birth[1] = other.birth[1]; birth[2] = other.birth[2];
    }
    return *this;
}

// --------------------------------- get -----------------------------------

const char* SIGN::getSurname() const { return surname; }
const char* SIGN::getName() const { return name; }
int SIGN::getZodiac() const { return zodiac; }
const char* SIGN::getZodiacName() const {
    return zodiac == NOT_SET ? "не задан" : ZODIAC_NAMES[zodiac];
}
int SIGN::getBirth(int i) const {
    if (i < 0 || i > 2) throw IndexException("Индекс даты рождения должен быть 0, 1 или 2.");
    return birth[i];
}
int SIGN::getDay() const { return birth[0]; }
int SIGN::getMonth() const { return birth[1]; }
int SIGN::getYear() const { return birth[2]; }

// --------------------------------- set -----------------------------------

void SIGN::setSurname(const char* sur) {
    checkText(sur, "Фамилия");
    char* tmp = copyString(sur);
    delete[] surname;
    surname = tmp;
}

void SIGN::setName(const char* nm) {
    checkText(nm, "Имя");
    char* tmp = copyString(nm);
    delete[] name;
    name = tmp;
}

void SIGN::setZodiac(int zodiacIndex) {
    checkZodiac(zodiacIndex);
    zodiac = zodiacIndex;
}

void SIGN::setZodiacByName(const char* zName) {
    checkText(zName, "Знак зодиака");
    for (int i = 0; i < ZODIAC_COUNT; i++) {
        if (std::strcmp(zName, ZODIAC_NAMES[i]) == 0) {
            zodiac = i;
            return;
        }
    }
    throw SignException("Такого знака зодиака не существует.");
}

void SIGN::setBirth(int day, int month, int year) {
    checkDate(day, month, year);
    birth[0] = day; birth[1] = month; birth[2] = year;
}

// ------------------------------ операторы --------------------------------

bool SIGN::operator<(const SIGN& other) const {
    if (zodiac != other.zodiac) return zodiac < other.zodiac;
    int c = std::strcmp(surname, other.surname);
    if (c != 0) return c < 0;
    return std::strcmp(name, other.name) < 0;
}

std::ostream& operator<<(std::ostream& os, const SIGN& s) {
    char oldFill = os.fill('0');
    os << s.surname << ' ' << s.name << " | " << s.getZodiacName() << " | "
       << std::setw(2) << s.birth[0] << '.'
       << std::setw(2) << s.birth[1] << '.'
       << std::setw(4) << s.birth[2];
    os.fill(oldFill);
    return os;
}

// Ввод. Для консоли (std::cin) выводятся подсказки; для остальных потоков
// данные читаются подряд, через пробел: фамилия имя знак день месяц год.
std::istream& operator>>(std::istream& is, SIGN& s) {
    const bool interactive = (&is == &std::cin);
    char sur[SIGN::MAX_WORD] = "";
    char nm[SIGN::MAX_WORD] = "";
    int zodiacNumber = 0, day = 0, month = 0, year = 0;

    if (interactive) std::cout << "Фамилия: ";
    if (!(is >> std::setw(SIGN::MAX_WORD) >> sur)) throw InputException("Не удалось прочитать фамилию.");

    if (interactive) std::cout << "Имя: ";
    if (!(is >> std::setw(SIGN::MAX_WORD) >> nm)) throw InputException("Не удалось прочитать имя.");

    if (interactive) {
        std::cout << "Знаки зодиака:\n";
        for (int i = 0; i < SIGN::ZODIAC_COUNT; i++)
            std::cout << "  " << (i + 1) << " - " << SIGN::zodiacName(i) << "\n";
        std::cout << "Номер знака зодиака (0 - определить автоматически по дате): ";
    }
    if (!(is >> zodiacNumber)) throw InputException("Знак зодиака нужно ввести числом 0..12.");

    if (interactive) std::cout << "День рождения: ";
    if (!(is >> day)) throw InputException("День нужно ввести числом.");
    if (interactive) std::cout << "Месяц рождения: ";
    if (!(is >> month)) throw InputException("Месяц нужно ввести числом.");
    if (interactive) std::cout << "Год рождения: ";
    if (!(is >> year)) throw InputException("Год нужно ввести числом.");

    // Все проверки до изменения объекта: при ошибке объект остается прежним
    SIGN::checkDate(day, month, year);
    int zodiacIndex;
    if (zodiacNumber == 0) zodiacIndex = SIGN::zodiacByDate(day, month);
    else if (zodiacNumber >= 1 && zodiacNumber <= SIGN::ZODIAC_COUNT) {
        zodiacIndex = zodiacNumber - 1;
        checkZodiacMatchesDate(zodiacIndex, day, month);   // знак должен соответствовать дате
    }
    else throw SignException("Номер знака зодиака должен быть от 0 до 12.");

    s.setSurname(sur);
    s.setName(nm);
    s.setZodiac(zodiacIndex);
    s.setBirth(day, month, year);
    return is;
}
