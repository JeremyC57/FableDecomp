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
CCharString::CCharString(const char* text, long length)
{
    if (!text || *text || length != -1) std::abort();
    constructed_object = this;
    ++constructed;
}
CCharString::~CCharString()
{
    destroyed_object = this;
    ++destroyed;
}
CCharString CScriptThing::NullString("", -1);
int main()
{
    return constructed == 1 && destroyed == 0 ? 0 : 1;
}
