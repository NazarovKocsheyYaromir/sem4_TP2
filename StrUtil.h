#ifndef STRUTIL_H
#define STRUTIL_H

// Создает в динамической памяти копию строки (nullptr трактуется как пустая строка).
// Память нужно освободить через delete[].
char* copyString(const char* src);

#endif
