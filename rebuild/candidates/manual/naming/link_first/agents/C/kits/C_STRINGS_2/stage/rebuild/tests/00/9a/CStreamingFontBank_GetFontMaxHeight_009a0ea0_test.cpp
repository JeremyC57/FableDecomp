// Behaviour test for 0x009A0EA0 CStreamingFontBank::GetFontMaxHeight: the font height (+0x04) as an unsigned number, converted to float.
// The method is declared by the shared header, not defined: the test links the row object.
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CSTREAMINGFONTBANK
#include "engine/CStreamingFontBank.h"
#include <cstdio>
int main()
{
    static unsigned long raw[sizeof(CStreamingFontBank) / 4]; const CStreamingFontBank* bank = (const CStreamingFontBank*)raw;
    raw[7] = 99;                                                                  // MaxHeight (+0x1C) is another member
    raw[1] = 24; bool ok = bank->CStreamingFontBank::GetFontMaxHeight() == 24.0f;
    raw[1] = 0; ok = ok && bank->CStreamingFontBank::GetFontMaxHeight() == 0.0f;
    raw[1] = 0x80000000ul; ok = ok && bank->CStreamingFontBank::GetFontMaxHeight() == 2147483648.0f;   // unsigned, not negative
    std::printf(ok ? "PASS_009a0ea0\n" : "FAIL_009a0ea0\n"); return ok ? 0 : 1;
}
