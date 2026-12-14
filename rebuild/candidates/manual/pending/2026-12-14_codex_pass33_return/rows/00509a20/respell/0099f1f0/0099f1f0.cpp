// Flags: /O2 /Oy /W3
// Leaf: ?Sprintf@CCharString@@QAAXPBDZZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
void __cdecl CCharString::Sprintf(const char* format, ...)
{
    CCharString* result = this;
    long size = strlen(format) + 0x400;
    char* buffer = size ? (char*)malloc(size) : 0;
    memset(buffer, 0, size);
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(buffer, size, format, args);
    va_end(args);
    buffer[size - 1] = 0;
    if (count <= size) {
        if (result->PStringData)
            result->UnassignString();
        if (buffer == 0)
            return;
        if (*buffer)
            result->PStringData = new CCharStringData(buffer);
    }
    if (buffer)
        free(buffer);
}