#ifndef TEXTANALYZER_H
#define TEXTANALYZER_H

#include <iostream>

// Читает текст из файла и выводит его, добавляя после каждого предложения
// число вхождений заданного слова. Используются файловые (ifstream/ofstream)
// и строковые (istringstream/ostringstream) потоки.
// Кодировка файлов - UTF-8.
class TextAnalyzer {
private:
    char* fileName;   // имя входного файла
    char* word;       // искомое слово (как ввел пользователь)
    char* text;       // загруженный текст (nullptr, если не загружен)
    int id;
    static int nextId;

    static int countWord(const char* sentence, const char* normalizedTarget);

public:
    TextAnalyzer();
    TextAnalyzer(const char* file, const char* searchWord);
    TextAnalyzer(const TextAnalyzer& other);
    ~TextAnalyzer();
    TextAnalyzer& operator=(const TextAnalyzer& other);

    // --- get ---
    const char* getFileName() const;
    const char* getWord() const;
    const char* getText() const;
    bool isLoaded() const;

    // --- set ---
    void setFileName(const char* file);
    void setWord(const char* searchWord);

    void loadFromFile();                               // чтение текста из файла
    void printText(std::ostream& os) const;            // вывод исходного текста
    int process(std::ostream& os) const;               // вывод с подсчетом, возвращает число предложений
    void saveResultToFile(const char* outFile) const;  // то же, но в файл

    friend std::ostream& operator<<(std::ostream& os, const TextAnalyzer& a);
};

#endif
