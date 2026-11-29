#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>

// Базовый класс всех исключений программы. Хранит поясняющий текст.
class LabException : public std::exception {
protected:
    char* message;
public:
    explicit LabException(const char* msg);
    LabException(const LabException& other);
    LabException& operator=(const LabException& other);
    ~LabException() noexcept override;
    const char* what() const noexcept override;
};

// Ошибка ввода пользователя (не число, пустая строка и т.п.)
class InputException : public LabException {
public:
    explicit InputException(const char* msg);
};

// Некорректная дата (день, месяц, год)
class DateException : public LabException {
public:
    explicit DateException(const char* msg);
};

// Некорректный знак зодиака
class SignException : public LabException {
public:
    explicit SignException(const char* msg);
};

// Выход за границы массива / списка
class IndexException : public LabException {
public:
    explicit IndexException(const char* msg);
};

// Ошибка работы с файлом
class FileException : public LabException {
public:
    explicit FileException(const char* msg);
};

// Недопустимое состояние объекта (например, текст еще не загружен)
class StateException : public LabException {
public:
    explicit StateException(const char* msg);
};

#endif
