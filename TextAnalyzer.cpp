#include "TextAnalyzer.h"
#include "Exceptions.h"
#include "StrUtil.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <string>

int TextAnalyzer::nextId = 1;

namespace {

const int MAX_TOKEN = 256;

bool isTerminator(char c) { return c == '.' || c == '!' || c == '?'; }

// Длина знака препинания, начинающегося в позиции p (0, если это не знак).
// Учитываются ASCII-знаки, «», и знаки из блока U+2000-U+207F (—, … и т.д.) в UTF-8.
int punctAt(const char* p, int remaining) {
    unsigned char c = static_cast<unsigned char>(p[0]);
    if (c < 128) return std::ispunct(c) ? 1 : 0;
    if (remaining >= 2 && c == 0xC2 &&
        (static_cast<unsigned char>(p[1]) == 0xAB || static_cast<unsigned char>(p[1]) == 0xBB))
        return 2;
    if (remaining >= 3 && c == 0xE2 &&
        (static_cast<unsigned char>(p[1]) == 0x80 || static_cast<unsigned char>(p[1]) == 0x81))
        return 3;
    return 0;
}

// Перевод в нижний регистр "на месте" (ASCII и кириллица в UTF-8)
void lowerInPlace(char* s) {
    for (int i = 0; s[i] != '\0';) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 128) {
            s[i] = static_cast<char>(std::tolower(c));
            i++;
        } else if (c == 0xD0 && s[i + 1] != '\0') {
            unsigned char n = static_cast<unsigned char>(s[i + 1]);
            if (n >= 0x90 && n <= 0x9F) {                 // А..П -> а..п
                s[i + 1] = static_cast<char>(n + 0x20);
            } else if (n >= 0xA0 && n <= 0xAF) {          // Р..Я -> р..я
                s[i] = static_cast<char>(0xD1);
                s[i + 1] = static_cast<char>(n - 0x20);
            } else if (n == 0x81) {                       // Ё -> ё
                s[i] = static_cast<char>(0xD1);
                s[i + 1] = static_cast<char>(0x91);
            }
            i += 2;
        } else {
            i++;
        }
    }
}

// Убирает знаки препинания по краям и приводит к нижнему регистру.
// Возвращает новую строку (delete[] - на вызывающем).
char* normalize(const char* s) {
    int b = 0, e = static_cast<int>(std::strlen(s));
    while (b < e) {
        int k = punctAt(s + b, e - b);
        if (k == 0) break;
        b += k;
    }
    while (e > b) {
        unsigned char c = static_cast<unsigned char>(s[e - 1]);
        if (c < 128 && std::ispunct(c)) {
            e--;
        } else if (e - b >= 2 && static_cast<unsigned char>(s[e - 2]) == 0xC2 &&
                   (c == 0xAB || c == 0xBB)) {
            e -= 2;
        } else if (e - b >= 3 && static_cast<unsigned char>(s[e - 3]) == 0xE2 &&
                   (static_cast<unsigned char>(s[e - 2]) == 0x80 ||
                    static_cast<unsigned char>(s[e - 2]) == 0x81)) {
            e -= 3;
        } else {
            break;
        }
    }
    char* res = new char[e - b + 1];
    std::memcpy(res, s + b, e - b);
    res[e - b] = '\0';
    lowerInPlace(res);
    return res;
}

// Позиция (не включительно) конца предложения, начинающегося с from.
// Знак конца - '.', '!' или '?' (в том числе "...", "?!"), за которым идет пробел
// или конец текста; поэтому "3.14" и "т.е." внутри предложения не разрывают его.
int findSentenceEnd(const char* t, int n, int from) {
    int j = from;
    while (j < n) {
        if (isTerminator(t[j])) {
            int k = j;
            while (k < n && isTerminator(t[k])) k++;
            // закрывающие кавычки/скобки сразу после знака
            while (k < n) {
                unsigned char c = static_cast<unsigned char>(t[k]);
                if (c == '"' || c == ')' || c == '\'') k++;
                else if (c == 0xC2 && k + 1 < n && static_cast<unsigned char>(t[k + 1]) == 0xBB) k += 2;
                else break;
            }
            if (k >= n || std::isspace(static_cast<unsigned char>(t[k]))) return k;
            j = k;
        } else {
            j++;
        }
    }
    return n;
}

}  // namespace

// ------------------------------ конструкторы -----------------------------

TextAnalyzer::TextAnalyzer()
    : fileName(copyString("")), word(copyString("")), text(nullptr), id(nextId++) {
    std::cout << "[TextAnalyzer #" << id << "] вызван конструктор без параметров\n";
}

TextAnalyzer::TextAnalyzer(const char* file, const char* searchWord)
    : fileName(copyString("")), word(copyString("")), text(nullptr), id(nextId++) {
    try {
        setFileName(file);
        setWord(searchWord);
    } catch (...) {
        delete[] fileName;
        delete[] word;
        throw;
    }
    std::cout << "[TextAnalyzer #" << id << "] вызван конструктор с параметрами\n";
}

TextAnalyzer::TextAnalyzer(const TextAnalyzer& other)
    : fileName(copyString(other.fileName)), word(copyString(other.word)),
      text(other.text ? copyString(other.text) : nullptr), id(nextId++) {
    std::cout << "[TextAnalyzer #" << id << "] вызван конструктор копирования (копия #"
              << other.id << ")\n";
}

TextAnalyzer::~TextAnalyzer() {
    std::cout << "[TextAnalyzer #" << id << "] вызван деструктор\n";
    delete[] fileName;
    delete[] word;
    delete[] text;
}

TextAnalyzer& TextAnalyzer::operator=(const TextAnalyzer& other) {
    if (this != &other) {
        char* f = copyString(other.fileName);
        char* w = copyString(other.word);
        char* t = other.text ? copyString(other.text) : nullptr;
        delete[] fileName;
        delete[] word;
        delete[] text;
        fileName = f;
        word = w;
        text = t;
    }
    return *this;
}

// --------------------------------- get/set -------------------------------

const char* TextAnalyzer::getFileName() const { return fileName; }
const char* TextAnalyzer::getWord() const { return word; }
const char* TextAnalyzer::getText() const { return text; }
bool TextAnalyzer::isLoaded() const { return text != nullptr; }

void TextAnalyzer::setFileName(const char* file) {
    if (file == nullptr || file[0] == '\0')
        throw InputException("Имя файла не может быть пустым.");
    char* tmp = copyString(file);
    delete[] fileName;
    fileName = tmp;
    delete[] text;          // текст относился к прежнему файлу
    text = nullptr;
}

void TextAnalyzer::setWord(const char* searchWord) {
    if (searchWord == nullptr || searchWord[0] == '\0')
        throw InputException("Слово не может быть пустым.");
    for (const char* p = searchWord; *p; p++)
        if (std::isspace(static_cast<unsigned char>(*p)))
            throw InputException("Нужно задать одно слово (без пробелов).");
    char* norm = normalize(searchWord);
    bool empty = (norm[0] == '\0');
    delete[] norm;
    if (empty) throw InputException("Слово не может состоять только из знаков препинания.");
    char* tmp = copyString(searchWord);
    delete[] word;
    word = tmp;
}

// ------------------------------- работа с текстом ------------------------

void TextAnalyzer::loadFromFile() {
    if (fileName[0] == '\0') throw StateException("Имя файла не задано.");
    std::ifstream in(fileName, std::ios::binary);
    if (!in) throw FileException("Не удалось открыть файл для чтения (проверьте имя и путь).");

    in.seekg(0, std::ios::end);
    std::streamoff size = in.tellg();
    in.seekg(0, std::ios::beg);
    if (size <= 0) throw FileException("Файл пуст.");

    char* buf = new char[static_cast<size_t>(size) + 1];
    in.read(buf, size);
    std::streamsize got = in.gcount();
    buf[got] = '\0';

    // Пропуск BOM (EF BB BF), если есть
    char* start = buf;
    if (got >= 3 && static_cast<unsigned char>(buf[0]) == 0xEF &&
        static_cast<unsigned char>(buf[1]) == 0xBB && static_cast<unsigned char>(buf[2]) == 0xBF)
        start = buf + 3;

    char* newText = copyString(start);
    delete[] buf;
    delete[] text;
    text = newText;
}

void TextAnalyzer::printText(std::ostream& os) const {
    if (!text) throw StateException("Текст не загружен. Сначала загрузите его из файла.");
    os << text;
    if (text[0] != '\0' && text[std::strlen(text) - 1] != '\n') os << '\n';
}

int TextAnalyzer::countWord(const char* sentence, const char* normalizedTarget) {
    std::string str(sentence);
    std::istringstream iss(str);          // строковый поток: разбиение на слова
    char token[MAX_TOKEN];
    int cnt = 0;
    while (iss >> std::setw(MAX_TOKEN) >> token) {
        char* norm = normalize(token);
        if (std::strcmp(norm, normalizedTarget) == 0) cnt++;
        delete[] norm;
    }
    return cnt;
}

int TextAnalyzer::process(std::ostream& os) const {
    if (!text) throw StateException("Текст не загружен. Сначала загрузите его из файла.");
    if (word[0] == '\0') throw StateException("Искомое слово не задано.");

    char* target = normalize(word);
    const int n = static_cast<int>(std::strlen(text));
    int pos = 0, sentences = 0;

    while (pos < n) {
        int end = findSentenceEnd(text, n, pos);
        int b = pos, e = end;
        pos = end;
        while (b < e && std::isspace(static_cast<unsigned char>(text[b]))) b++;
        while (e > b && std::isspace(static_cast<unsigned char>(text[e - 1]))) e--;
        if (b == e) continue;

        char* sentence = new char[e - b + 1];
        std::memcpy(sentence, text + b, e - b);
        sentence[e - b] = '\0';

        int cnt = countWord(sentence, target);
        std::ostringstream note;          // строковый поток: формирование пометки
        note << " [слово \"" << word << "\": " << cnt << "]";
        os << sentence << note.str() << '\n';

        delete[] sentence;
        sentences++;
    }
    delete[] target;
    return sentences;
}

void TextAnalyzer::saveResultToFile(const char* outFile) const {
    if (outFile == nullptr || outFile[0] == '\0')
        throw InputException("Имя выходного файла не может быть пустым.");
    if (std::strcmp(outFile, fileName) == 0)
        throw FileException("Нельзя записывать результат поверх исходного файла.");
    if (!text) throw StateException("Текст не загружен. Сначала загрузите его из файла.");
    std::ofstream out(outFile);
    if (!out) throw FileException("Не удалось открыть файл для записи.");
    process(out);
    if (!out) throw FileException("Ошибка при записи в файл.");
}

std::ostream& operator<<(std::ostream& os, const TextAnalyzer& a) {
    a.process(os);
    return os;
}
