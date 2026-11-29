#include <iostream>
#include <iomanip>
#include <limits>
#include "SIGN.h"
#include "SignList.h"
#include "TextAnalyzer.h"
#include "Exceptions.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using std::cin;
using std::cout;

// ---------------------------- ввод с клавиатуры ---------------------------

static int readInt(const char* prompt) {
    cout << prompt;
    int v;
    if (!(cin >> v)) throw InputException("Ожидалось целое число.");
    return v;
}

// Читает строку целиком (имя файла может содержать пробелы)
static void readLine(const char* prompt, char* buf, int size) {
    cout << prompt;
    cin >> std::ws;
    if (!cin.getline(buf, size)) throw InputException("Не удалось прочитать строку (слишком длинная?).");
}

// Возвращает false, если ввод закончился (EOF) и продолжать нельзя
static bool recoverInput() {
    if (cin.eof()) return false;
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}

// --------------------------------- задание 1 ------------------------------

static void runTask1() {
    SignList list;
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Задание 1: SIGN (стандартные потоки) ===\n"
             << "1 - Добавить человека (записи автоматически упорядочиваются по знаку зодиака)\n"
             << "2 - Показать все записи\n"
             << "3 - Показать людей, родившихся в заданном месяце\n"
             << "4 - Удалить запись по номеру\n"
             << "0 - Назад\n";
        try {
            choice = readInt("Ваш выбор: ");
            switch (choice) {
            case 1: {
                SIGN s;
                cin >> s;
                list += s;
                cout << "Запись добавлена.\n";
                break;
            }
            case 2:
                cout << list;
                break;
            case 3: {
                int month = readInt("Введите номер месяца (1-12): ");
                cout << "Родившиеся в месяце " << month << ":\n";
                if (list.printByMonth(cout, month) == 0)
                    cout << "  Людей, родившихся в этом месяце, нет.\n";
                break;
            }
            case 4: {
                cout << list;
                if (list.getCount() > 0) {
                    int n = readInt("Номер удаляемой записи: ");
                    list.remove(n - 1);
                    cout << "Запись удалена.\n";
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Нет такого пункта меню.\n";
            }
        } catch (const LabException& e) {
            cout << "Ошибка: " << e.what() << "\n";
            if (!recoverInput()) return;
        }
    }
}

// --------------------------------- задание 2 ------------------------------

static void runTask2() {
    TextAnalyzer analyzer;
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Задание 2: файловые и строковые потоки ===\n"
             << "Файл: " << (analyzer.getFileName()[0] ? analyzer.getFileName() : "(не задан)")
             << " | Слово: " << (analyzer.getWord()[0] ? analyzer.getWord() : "(не задано)")
             << " | Текст: " << (analyzer.isLoaded() ? "загружен" : "не загружен") << "\n"
             << "1 - Задать имя файла\n"
             << "2 - Задать искомое слово\n"
             << "3 - Загрузить текст из файла\n"
             << "4 - Показать исходный текст\n"
             << "5 - Показать текст с подсчетом слова в каждом предложении\n"
             << "6 - Сохранить результат в файл\n"
             << "0 - Назад\n";
        try {
            choice = readInt("Ваш выбор: ");
            switch (choice) {
            case 1: {
                char buf[512];
                readLine("Имя файла: ", buf, sizeof(buf));
                analyzer.setFileName(buf);
                break;
            }
            case 2: {
                char buf[512];
                cout << "Слово: ";
                if (!(cin >> std::setw(sizeof(buf)) >> buf)) throw InputException("Не удалось прочитать слово.");
                analyzer.setWord(buf);
                break;
            }
            case 3:
                analyzer.loadFromFile();
                cout << "Текст успешно загружен.\n";
                break;
            case 4:
                cout << "----- исходный текст -----\n";
                analyzer.printText(cout);
                cout << "--------------------------\n";
                break;
            case 5:
                cout << "----- результат -----\n";
                cout << analyzer;
                cout << "---------------------\n";
                break;
            case 6: {
                char buf[512];
                readLine("Имя файла для результата: ", buf, sizeof(buf));
                analyzer.saveResultToFile(buf);
                cout << "Результат сохранен в файл " << buf << "\n";
                break;
            }
            case 0:
                break;
            default:
                cout << "Нет такого пункта меню.\n";
            }
        } catch (const LabException& e) {
            cout << "Ошибка: " << e.what() << "\n";
            if (!recoverInput()) return;
        }
    }
}

// ---------------------------------- main ----------------------------------

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    int choice = -1;
    while (choice != 0) {
        cout << "\n===== Лабораторная работа №2, вариант 17 =====\n"
             << "1 - Задание 1: класс SIGN (стандартные потоки)\n"
             << "2 - Задание 2: файловые и строковые потоки\n"
             << "0 - Выход\n";
        try {
            choice = readInt("Ваш выбор: ");
            if (choice == 1) runTask1();
            else if (choice == 2) runTask2(); //как-то лень писать case
            else if (choice != 0) cout << "Нет такого пункта меню.\n";
        } catch (const LabException& e) {
            cout << "Ошибка: " << e.what() << "\n";
            if (!recoverInput()) break;
        } catch (const std::exception& e) {
            cout << "Системная ошибка: " << e.what() << "\n";
            break;
        }
    }
    cout << "Завершение работы.\n";
    return 0;
}
