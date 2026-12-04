#include <stdio.h>
#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
typedef __wchar_t WrapWide;
#else
typedef wchar_t WrapWide;
#endif
#include <string.h>
extern const char* __fastcall WordWrap_FindNextLineA(const char*,unsigned,const char**);
unsigned __fastcall measureChar(WrapWide) { return 1; }
unsigned (__fastcall* GetWidthW)(WrapWide) = measureChar;
unsigned g_uCP = 1252;
unsigned g_uOption = 0;
int g_bIsNT = 1;
WrapWide g_szUniErrChar[2] = { 0xfffd, 0 };
char g_szMBErrChar[3] = { '?', 0, 0 };
static unsigned nextAt,endAt,wideCalls;
static const wchar_t* expected;
static bool wrongWide;
const WrapWide* __fastcall WordWrap_FindNextLineW(const WrapWide* s,unsigned width,const WrapWide** end)
{
    ++wideCalls;
    if (width!=27) wrongWide=true;
    if (expected) {
        const wchar_t* p=expected;
        const WrapWide* q=s;
        while (*p && *p==*q) { ++p; ++q; }
        if (*p!=*q) wrongWide=true;
    }
    *end=endAt == ~0u ? 0 : s+endAt;
    return nextAt == ~0u ? 0 : s+nextAt;
}
int main()
{
    static const char text[]="abcdef";
    expected=L"abcdef";
    unsigned cases=0;
    for (unsigned next=0; next<=7; ++next) {
        for (unsigned end=0; end<=7; ++end) {
            nextAt=next==7 ? ~0u : next;
            endAt=end==7 ? ~0u : end;
            const char* last=text+2;
            const char* got=WordWrap_FindNextLineA(text,27,&last);
            if (got!=(next==7 ? 0 : text+next) || last!=(end==7 ? text+2 : text+end) || wrongWide) return 1;
            ++cases;
        }
    }
    const char* last=text;
    if (WordWrap_FindNextLineA(0,27,&last) || last) return 2;
    last=text;
    if (WordWrap_FindNextLineA("",27,&last) || last) return 3;
    GetWidthW=0;last=text;
    if (WordWrap_FindNextLineA(text,27,&last) || last) return 4;
    GetWidthW=measureChar;g_uCP=99999;last=text;
    if (WordWrap_FindNextLineA(text,27,&last) || last || wideCalls!=64) return 5;
    static char longLine[8300];memset(longLine,'x',sizeof(longLine)-1);
    g_uCP=1252;expected=0;nextAt=endAt=~0u;last=text;
    if (WordWrap_FindNextLineA(longLine,27,&last)!=longLine+8191 || last!=text) return 6;
    g_bIsNT=0;g_szUniErrChar[0]=L'b';g_szMBErrChar[0]='?';
    expected=L"a?cdef";nextAt=2;endAt=1;
    if (WordWrap_FindNextLineA(text,27,&last)!=text+2 || last!=text+1 || wrongWide) return 7;
    g_uOption=2;expected=L"abcdef";
    if (WordWrap_FindNextLineA(text,27,&last)!=text+2 || wrongWide) return 8;
    printf("00a10560_TEST PASS %u word-wrap cases\n",cases+7);
    return 0;
}
