#include "StrUtil.h"
#include <cstring>

char* copyString(const char* src) {
    if (src == nullptr) src = "";
    char* dst = new char[std::strlen(src) + 1];
    std::strcpy(dst, src);
    return dst;
}
