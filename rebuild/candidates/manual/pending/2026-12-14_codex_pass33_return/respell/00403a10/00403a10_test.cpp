#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASCHARARRAY_DECL_PASS33
#include "fable_string.h"
#include <stdio.h>
#include <string.h>

const char CCharString::NullChar = 0;
static bool check(CCharStringData* storage, char* text, unsigned long n)
{
    if (storage) {
        memcpy(&storage->Data, &text, sizeof(text));
        memcpy(reinterpret_cast<char*>(&storage->Data)+4, &n, sizeof(n));
    }
    const CCharString& string = *reinterpret_cast<const CCharString*>(&storage);
    const char* result = string.GetAsCharArray();
    if (storage) return result == text;
    return result && !*result && result == string.GetAsCharArray();
}
int main()
{
    CCharStringData storage;
    char bytes[1026];
    memset(bytes,'x',sizeof(bytes));
    if (!check(0, 0, 0)) return 1;
    for (unsigned long n=0; n<=1024; ++n) {
        bytes[n]=0;
        if (!check(&storage, bytes, n)) return 2;
        if (!check(&storage, bytes+1, n)) return 3;
        bytes[n]='x';
    }
    if (!check(&storage, 0, 0)) return 4;
    puts("00403a10_TEST PASS 2052");
    return 0;
}
