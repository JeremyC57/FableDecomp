#include <cstdio>
#include <new>
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#include "libpk/PKCWideString.h"

// The destructor of the wide string frees the text that it owns and clears the pointer; without a text it does nothing.
int main()
{
    void* mem[2];
    mem[0] = operator new(64);
    mem[1] = (void*)32;
    ((PKCWideString*)mem)->~PKCWideString();
    if (mem[0] != 0) { printf("FAIL nonnull\n"); return 1; }

    // null case: must be a no-op, no crash
    mem[0] = 0;
    mem[1] = (void*)7;
    ((PKCWideString*)mem)->~PKCWideString();
    if (mem[0] != 0 || mem[1] != (void*)7) { printf("FAIL nullcase\n"); return 1; }

    printf("ONREADFINISHED_OK\n");
    return 0;
}
