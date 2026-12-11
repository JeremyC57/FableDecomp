// The parser and string operations in this fixture are separately compiled retail owners.
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/C2DExtentsF.h"
#include "engine/C2DBoxF.h"
class CFontBank;
class CPlayerGui {
public:
    static void __fastcall FormatStringForArea(const C2DBoxF&, const CFontBank&,
                                               const CWideString&, CWideString&);
};
long CWideString::NoStrings = 0;
unsigned short g_FableEmptyWideString_0129A8E0[1] = {0};
unsigned short g_FableEmptyWideString[1] = {0};
static unsigned reads, xConversions, yConversions, sample;
static float xscale;
static float glyph(wchar_t c) {
    if (c==L' ') return 0.75f+0.5f*(sample%5);
    return 0.5f+0.25f*((unsigned(c)*7+sample)%15);
}
class TestFont {
public:
    virtual ~TestFont() {}
    virtual C2DExtentsF GetStringExtents(const wchar_t* s,bool spaces) const {
        if (spaces) std::abort();
        float width=0;
        for (;*s;++s) width+=glyph(*s);
        ++reads;
        return C2DExtentsF(width,13.0f);
    }
};
float __fastcall GFAXToVX(float x) { ++xConversions; return x*xscale; }
float __fastcall GFAYToVY(float y) { if (y!=13.0f) std::abort(); ++yConversions; return y*0.5f; }
static bool separator(wchar_t c) { return c==L' ' || c==L'\r' || c==L'\n' || c==L'\t'; }
static unsigned reference(const wchar_t* text,const wchar_t* prefix,float width,wchar_t* result) {
    std::wcscpy(result,prefix);
    wchar_t* dest=result+std::wcslen(result);
    long used=0;
    unsigned tokens=0;
    while (*text && !separator(*text)) {
        const wchar_t* begin=text;
        float measured=0;
        while (*text && !separator(*text)) measured+=glyph(*text++);
        ++tokens;
        const long word=long(measured*xscale);
        const float gap=glyph(L' ')*xscale;
        const long end=used+word;
        bool fits=end<width;
        if (!fits) *dest++=L'\n';
        while(begin!=text) *dest++=*begin++;
        if (fits && end+long(gap)>=width) { *dest++=L'\n'; used=0; }
        else {
            *dest++=L' ';
            used=fits ? end+long(gap) : long(word+gap);
        }
        while(separator(*text)) ++text;
    }
    *dest=0;
    return tokens;
}
int main() {
    const wchar_t* texts[]={L"",L" ",L"  first",L"one",L"one two three",
        L"a\tb\r\nc",L"longword x yy ",L"a\n\n\tb \rc",L"\x03a9\x00e9 xy",L"q q q q q",L"ABCD\t \n"};
    const wchar_t* prefixes[]={L"",L"prev:",L"\n"};
    const float widths[]={-1,0,0.25f,1,2,2.5f,4,7,10,15.75f,32,1024};
    const float scales[]={0.5f,1.0f,1.25f,2};
    TestFont font;
    unsigned cases=0,totalTokens=0;
    for (sample=0;sample<8;++sample) for (unsigned si=0;si<4;++si)
        for (unsigned wi=0;wi<sizeof(widths)/sizeof(*widths);++wi)
            for (unsigned ti=0;ti<sizeof(texts)/sizeof(*texts);++ti)
                for (unsigned pi=0;pi<3;++pi) {
                    xscale=scales[si];
                    C2DBoxF area;
                    area.TLX=sample-3.0f; area.BRX=area.TLX+widths[wi];
                    area.TLY=-2; area.BRY=2;
                    wchar_t expected[256];
                    const unsigned count=reference(texts[ti],prefixes[pi],area.BRX-area.TLX,expected);
                    reads=xConversions=yConversions=0;
                    CWideString in(texts[ti]),out(prefixes[pi]);
                    CPlayerGui::FormatStringForArea(area,reinterpret_cast<const CFontBank&>(font),in,out);
                    if(std::wcscmp(out.GetAsCharArray(),expected) || reads!=2*count ||
                       xConversions!=reads || yConversions!=reads || std::wcscmp(in.GetAsCharArray(),texts[ti])) {
                        std::printf("format failure sample %u scale %u width %u input %u prefix %u\n",sample,si,wi,ti,pi);
                        return 1;
                    }
                    ++cases; totalTokens+=count;
                }
    std::printf("%u GUI formatting cases, %u words\n00437d10_TEST PASS\n",cases,totalTokens);
    return 0;
}
