// Behaviour test for 0x0042A990 CCharString::operator<: the shared header's own body (the text that the row emits), called through a member
// pointer, over hand-made string data. CBasicString<char>::operator< is the header's body of 0x00429950.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"

static char g_data[8][20];   // CCharStringData: text pointer, length, data length and flag, reference count (17 bytes, packed)
static const CCharString& Make(int i, const char* text)
{
    static void* strings[8];
    unsigned long n = text ? (unsigned long)std::strlen(text) : 0;
    std::memcpy(g_data[i], &text, 4); std::memcpy(g_data[i] + 4, &n, 4);
    strings[i] = text ? g_data[i] : 0;
    return *reinterpret_cast<const CCharString*>(&strings[i]);
}
typedef bool (CCharString::*Less)(const CCharString&) const;
int main()
{
    Less less = &CCharString::operator<;
    const CCharString& none = Make(0, 0); const CCharString& none2 = Make(1, 0); const CCharString& a = Make(2, "abc");
    const CCharString& b = Make(3, "b"); const CCharString& a2 = Make(4, "abc"); const CCharString& longer = Make(5, "abcd"); const CCharString& empty = Make(6, "");
    int ok = sizeof(CCharString) == 4;
    ok = ok && !(a.*less)(a) && !(none.*less)(none2);          // the same data pointer, two empty strings
    ok = ok && (none.*less)(a) && !(a.*less)(none);            // an empty string sorts first
    ok = ok && (none.*less)(empty) && !(empty.*less)(none);    // also before a string with a text of length 0
    ok = ok && (a.*less)(b) && !(b.*less)(a);                  // by text: the longer "abc" before "b" (FastCompare orders by length)
    ok = ok && !(a.*less)(a2) && !(a2.*less)(a);               // equal texts in two places
    ok = ok && (a.*less)(longer) && !(longer.*less)(a);        // a prefix sorts first
    if (!ok) { std::printf("0042a990_TEST FAIL\n"); return 1; }
    std::printf("0042a990_TEST PASS\n");
    return 0;
}
