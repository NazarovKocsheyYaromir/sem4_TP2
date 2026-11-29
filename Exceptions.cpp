#include "Exceptions.h"
#include "StrUtil.h"

LabException::LabException(const char* msg) : message(copyString(msg)) {}

LabException::LabException(const LabException& other)
    : std::exception(other), message(copyString(other.message)) {}

LabException& LabException::operator=(const LabException& other) {
    if (this != &other) {
        char* tmp = copyString(other.message);
        delete[] message;
        message = tmp;
    }
    return *this;
}

LabException::~LabException() noexcept { delete[] message; }

const char* LabException::what() const noexcept { return message; }

InputException::InputException(const char* msg) : LabException(msg) {}
DateException::DateException(const char* msg) : LabException(msg) {}
SignException::SignException(const char* msg) : LabException(msg) {}
IndexException::IndexException(const char* msg) : LabException(msg) {}
FileException::FileException(const char* msg) : LabException(msg) {}
StateException::StateException(const char* msg) : LabException(msg) {}
