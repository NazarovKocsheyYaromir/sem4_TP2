#ifndef SIGN_H
#define SIGN_H

#include <iostream>

// Запись о человеке: фамилия, имя, знак зодиака, дата рождения.
class SIGN {
public:
    enum {
        ZODIAC_COUNT = 12,  // число знаков зодиака
        MAX_WORD = 256,     // максимальная длина вводимого слова
        MIN_YEAR = 1900,
        MAX_YEAR = 2100,
        NOT_SET = -1        // знак зодиака не задан
    };

private:
    char* surname;   // фамилия (динамическая строка)
    char* name;      // имя (динамическая строка)
    int zodiac;      // индекс знака зодиака 0..11 (порядок как в таблице знаков) или NOT_SET
    int birth[3];    // день рождения: {день, месяц, год}
    int id;          // номер объекта (для вывода сообщений о конструкторах/деструкторах)
    static int nextId;

    static void checkText(const char* s, const char* what);
    static void checkZodiac(int index);

public:
    SIGN();
    SIGN(const char* sur, const char* nm, int zodiacIndex, int day, int month, int year);
    SIGN(const SIGN& other);
    ~SIGN();
    SIGN& operator=(const SIGN& other);

    // --- get ---
    const char* getSurname() const;
    const char* getName() const;
    int getZodiac() const;                // индекс 0..11
    const char* getZodiacName() const;    // название знака
    int getBirth(int i) const;            // 0 - день, 1 - месяц, 2 - год
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // --- set ---
    void setSurname(const char* sur);
    void setName(const char* nm);
    void setZodiac(int zodiacIndex);
    void setZodiacByName(const char* zodiacName);
    void setBirth(int day, int month, int year);

    // Упорядочение: по знаку зодиака, затем по фамилии и имени
    bool operator<(const SIGN& other) const;

    // --- вспомогательные статические функции ---
    static const char* zodiacName(int index);
    static int zodiacByDate(int day, int month);
    static void checkDate(int day, int month, int year);

    friend std::ostream& operator<<(std::ostream& os, const SIGN& s);
    friend std::istream& operator>>(std::istream& is, SIGN& s);
};

#endif
