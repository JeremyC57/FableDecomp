#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include "fable_string.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

static int constructed;
static int destroyed;
static CCharString* constructed_object;
static CCharString* destroyed_object;
struct VerifyAtExit {
    ~VerifyAtExit()
    {
        if (constructed != 1 || destroyed != 1 || constructed_object != destroyed_object)
            std::abort();
        std::puts("AUTO_TINY_0122ae60_TEST PASS");
    }
};
static VerifyAtExit verify;
inline CCharString::CCharString(const char* text, long length)
{
    if (!text || *text || length != -1) std::abort();
    constructed_object = this;
    ++constructed;
}
inline CCharString::~CCharString()
{
    destroyed_object = this;
    ++destroyed;
}
#include "0122ae60.cpp"
int main()
{
    return constructed == 1 && destroyed == 0 ? 0 : 1;
}
