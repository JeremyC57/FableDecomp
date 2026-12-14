#ifndef FABLE_FORMAT_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#endif
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#ifdef FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_FORMAT_OWNERS
#define FABLE_RETAIL_SUBTITLE_WRAP_BODY_PASS29
#endif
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
#define FABLE_RETAIL_PLAYERGUI_FORMAT_STRING_PASS32
#define FABLE_RETAIL_CWSTRINGPARSER_READUNTIL
#define FABLE_RETAIL_CWSTRINGPARSER_INIT
#include "engine/CWStringParser.h"
#include "engine/CWParsedItem.h"

#ifndef FABLE_TEST_WITH_FORMAT_OWNERS
struct TextStorage {
    const CWideString* owner;
    wchar_t data[512];
};
static TextStorage texts[32];
static TextStorage& storage(const CWideString* owner) {
    for (unsigned i=0;i<32;++i)
        if (texts[i].owner==owner) return texts[i];
    std::abort();
    return texts[0];
}
static void acquire(const CWideString* owner,const wchar_t* data) {
    if (std::wcslen(data)>=512) std::abort();
    for (unsigned i=0;i<32;++i) {
        if (!texts[i].owner) {
            texts[i].owner=owner;
            std::wcscpy(texts[i].data,data);
            return;
        }
    }
    std::abort();
}
inline CWideString::CWideString() : PStringData(0) { acquire(this,L""); }
inline CWideString::CWideString(const wchar_t* text) : PStringData(0) { acquire(this,text); }
inline CWideString::CWideString(const CWideString& source) : PStringData(0) { acquire(this,storage(&source).data); }
inline CWideString::~CWideString() { storage(this).owner=0; }
inline const wchar_t* CWideString::GetAsCharArray() const { return storage(this).data; }
inline CWideString::operator const wchar_t*() const { return storage(this).data; }
inline const CWideString& CWideString::operator+=(const wchar_t* text) {
    wchar_t* dest=storage(this).data;
    if(std::wcslen(dest)+std::wcslen(text)>=512) std::abort();
    std::wcscat(dest,text);
    return *this;
}
inline const CWideString& CWideString::operator+=(const CWideString& other) {
    return *this+=storage(&other).data;
}
inline CWideString __fastcall operator+(const CWideString& first,const wchar_t* suffix) {
    CWideString result(first);
    result+=suffix;
    return result;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline void CWStringParser::Init(const unsigned short* text) { String=text;StringPos=0;Line=1; }
static bool isSeparator(wchar_t c) { return c&&std::wcschr(L" \r\n\t",c)!=0; }
inline long CWStringParser::SkipWhitespace() {
    const unsigned begin=StringPos;
    while (isSeparator(String[StringPos])) {
        if(String[StringPos]=='\n') ++Line;
        ++StringPos;
    }
    return long(StringPos-begin);
}
inline const CWideString& CWParsedItem::GetString() const { return String; }
inline bool CWStringParser::ReadAsStringUntilWhitespace(CWParsedItem* output) {
    const unsigned begin=StringPos;
    while(String[StringPos]&&!isSeparator(String[StringPos])) ++StringPos;
    if(begin==StringPos)return false;
    unsigned count=StringPos-begin;
    wchar_t* dest=storage(&output->GetString()).data;
    if(count>=512) std::abort();
    for (unsigned i=0;i<count;++i) dest[i]=String[begin+i];
    dest[count]=0;
    return true;
}

static void checkFixtureOperations() {
    CBaseClass base;CWParsedItem item;unsigned long parserData[4]={0};
    CWStringParser* parser=reinterpret_cast<CWStringParser*>(parserData);
    parser->Init(L" word");if(parser->SkipWhitespace()!=1||!parser->ReadAsStringUntilWhitespace(&item))std::abort();
    CWideString empty,word(item.GetString()),joined=word+L"!";
    empty+=word;empty+=L"!";
    if(std::wcscmp(empty.GetAsCharArray(),static_cast<const wchar_t*>(joined)))std::abort();
}
#endif

#else
#include <string>
namespace FormatFixture {
struct C2DExtentsF { float x,y; C2DExtentsF(float w,float h):x(w),y(h){} };
struct C2DBoxF {float TLX,TLY,BRX,BRY;float GetWidth() const{return BRX-TLX;}};
struct CWideString {
    std::wstring value;
    CWideString(const wchar_t* p=L""):value(p){}
    const wchar_t* GetAsCharArray()const{return value.c_str();}
    CWideString& operator+=(const CWideString& s){value+=s.value;return *this;}
};
CWideString operator+(CWideString a,const wchar_t* b){a.value+=b;return a;}
struct CWParsedItem {CWideString item;const CWideString& GetString()const{return item;}};
struct CWStringParser {
    const wchar_t* p;
    CWStringParser(const CWideString& s):p(s.GetAsCharArray()){}
    bool blank()const{return *p&&wcschr(L" \r\n\t",*p)!=0;}
    bool ReadAsStringUntilWhitespace(CWParsedItem* out){
        const wchar_t* start=p;while(*p&&!blank())++p;
        out->item.value.assign(start,p-start);return p!=start;
    }
    void SkipWhitespace(){while(blank())++p;}
};
float __fastcall GFAXToVX(float);
float __fastcall GFAYToVY(float);
class CFontBank {
public:
    virtual ~CFontBank(){}
    virtual C2DExtentsF GetStringExtents(const wchar_t*,bool)const=0;
    float GetVStringWidth(const CWideString& s) const {
        C2DExtentsF e=GetStringExtents(s.GetAsCharArray(),false);
        GFAYToVY(e.y);return GFAXToVX(e.x);
    }
};
class CPlayerGui {public: static void __fastcall FormatStringForArea(const C2DBoxF&,const CFontBank&,const CWideString&,CWideString&);};
#define FABLE_TEST_FORMAT_MODEL
#define FABLE_FASTCALL __fastcall
#include "00437d10.cpp"
#endif
static unsigned reads, xConversions, yConversions, sample;
static float xscale;
static float glyph(wchar_t c) {
    if (c==L' ') return 0.75f+0.5f*(sample%5);
    return 0.5f+0.25f*((unsigned(c)*7+sample)%15);
}
class TestFont
#ifndef FABLE_TEST_LINK_SUBJECT
    : public CFontBank
#endif
{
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
#ifndef FABLE_TEST_WITH_FORMAT_OWNERS
inline float __fastcall GFAXToVX(float x) { ++xConversions; return x*xscale; }
inline float __fastcall GFAYToVY(float y) { if (y!=13.0f) std::abort(); ++yConversions; return y*0.5f; }
#else
#include <new>
#include <string.h>
unsigned short g_EmptyWideString[1]={0};
struct forward_iterator_tag {};
struct CBasicStringW {
    unsigned short* first;unsigned short* last;unsigned short* limit;
    void _M_range_initialize(const unsigned short*,const unsigned short*,const forward_iterator_tag&);
    CBasicStringW& _M_append(const unsigned short*,const unsigned short*,const forward_iterator_tag&);
};
void CBasicStringW::_M_range_initialize(const unsigned short* begin,const unsigned short* end,const forward_iterator_tag&){
    const unsigned size=end-begin;first=static_cast<unsigned short*>(std::malloc((size+1)*sizeof(unsigned short)));if(!first)std::abort();
    memcpy(first,begin,size*sizeof(unsigned short));last=first+size;*last=0;limit=last+1;
}
CBasicStringW& CBasicStringW::_M_append(const unsigned short* begin,const unsigned short* end,const forward_iterator_tag&){
    const unsigned old=first?last-first:0,add=end-begin;
    unsigned short* text=static_cast<unsigned short*>(std::malloc((old+add+1)*sizeof(unsigned short)));if(!text)std::abort();
    if(old)memcpy(text,first,old*sizeof(unsigned short));
    if(add)memcpy(text+old,begin,add*sizeof(unsigned short));
    std::free(first);first=text;last=first+old+add;*last=0;limit=last+1;return *this;
}
void CWideString::SetAsSubString(const wchar_t* data,long length) {
    if(length<0||length>510)std::abort();wchar_t text[512];memcpy(text,data,length*sizeof(wchar_t));text[length]=0;
    this->~CWideString();new(this) CWideString(text);
}

class CSystemManager {};
class C2DExtentsI { public: long X,Y; C2DExtentsI(long x,long y):X(x),Y(y){} C2DExtentsI(const C2DExtentsI& a):X(a.X),Y(a.Y){} };
class CDisplayManager { public: const C2DExtentsI GetRenderTargetDimensions(); };
static unsigned long systemStorage[28],displayObject;static unsigned dimensions;
double VIRTUAL_SCREEN_WIDTH=1, VIRTUAL_SCREEN_HEIGHT=0.5;
CSystemManager* __fastcall GFGetSystemManager(){systemStorage[24]=reinterpret_cast<unsigned>(&displayObject);return reinterpret_cast<CSystemManager*>(systemStorage);}
const C2DExtentsI CDisplayManager::GetRenderTargetDimensions(){if(this!=reinterpret_cast<CDisplayManager*>(&displayObject))std::abort();++dimensions;return C2DExtentsI(1,1);}
#endif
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
static int exercise() {
#if defined(FABLE_TEST_LINK_SUBJECT) && !defined(FABLE_TEST_WITH_FORMAT_OWNERS)
    checkFixtureOperations();xscale=1;
    if(GFAXToVX(2)!=2||GFAYToVY(13)!=6.5f)std::abort();
#endif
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
#ifdef FABLE_TEST_WITH_FORMAT_OWNERS
                    VIRTUAL_SCREEN_WIDTH=xscale; dimensions=0;
#endif
                    C2DBoxF area;
                    area.TLX=sample-3.0f; area.BRX=area.TLX+widths[wi];
                    area.TLY=-2; area.BRY=2;
                    wchar_t expected[256];
                    const unsigned count=reference(texts[ti],prefixes[pi],area.BRX-area.TLX,expected);
                    reads=xConversions=yConversions=0;
                    CWideString in(texts[ti]),out(prefixes[pi]);
                    CPlayerGui::FormatStringForArea(area,reinterpret_cast<const CFontBank&>(font),in,out);
                    if(std::wcscmp(out.GetAsCharArray(),expected) || reads!=2*count ||
                       #ifndef FABLE_TEST_WITH_FORMAT_OWNERS
                       xConversions!=reads || yConversions!=reads ||
#else
                       dimensions!=2*reads ||
#endif
                       std::wcscmp(in.GetAsCharArray(),texts[ti])) {
                        std::printf("format failure sample %u scale %u width %u input %u prefix %u\n",sample,si,wi,ti,pi);
                        return 1;
                    }
                    ++cases; totalTokens+=count;
                }
    std::printf("%u GUI formatting cases, %u words\n00437d10_TEST PASS\n",cases,totalTokens);
    return 0;
}

#ifndef FABLE_TEST_LINK_SUBJECT
}
int main(){ return FormatFixture::exercise(); }
#else
int main(){ return exercise(); }
#endif
