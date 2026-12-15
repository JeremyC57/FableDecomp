#ifndef FABLE_ENGINE_WORDWRAP_H
#define FABLE_ENGINE_WORDWRAP_H
#include "rebuild_abi.h"

#ifdef FABLE_RETAIL_WORDWRAP_PASS32
// CodeView wordwrap.obj uses native wide characters in both debug donors. The
// production pass uses the packet's unsigned-short ABI; the historic ABI is
// exercised separately against the existing WordWrapWideChar declaration.
#ifdef FABLE_RETAIL_WORDWRAP_NATIVE_WIDE
#include "engine/WordWrapWideChar.h"
typedef FableWordWrapWideChar WordWrapCharacter;
#else
typedef unsigned short WordWrapCharacter;
#endif

class WordWrap_String {
    const char* m_pszSource;
    int m_iTokens;
    char* m_pszFirstToken;
public:
    WordWrap_String();
    WordWrap_String(const char* source);
    ~WordWrap_String();
    int Tokenize(char** destination);
    int TokenizeA(char** destination);
    int TokenizeW(WordWrapCharacter** destination);
    void ClearTokens(char** tokens);
    void InitTokens(char**& tokens,int count);
};
FABLE_STATIC_ASSERT(sizeof(WordWrap_String)==12);
extern unsigned int g_uCP;
#ifdef FABLE_RETAIL_WORDWRAP_ENTRY_NATIVE_PASS33
// The landed width callback and line-finder caller use WordWrapWideChar.
// Keep the other helpers in the tree's default 16-bit code-unit ABI.
#include "engine/WordWrapWideChar.h"
extern unsigned (FABLE_FASTCALL *GetWidthW)(FableWordWrapWideChar);
const FableWordWrapWideChar* FABLE_FASTCALL WordWrap_FindNextLineW(const FableWordWrapWideChar*,unsigned,const FableWordWrapWideChar**);
// 0x00A10310, spelt with native wide characters as Ego_r and FableWin record it (?WordWrap_FindNonWhiteSpaceForward@@YIPB_WPB_W@Z).
const FableWordWrapWideChar* FABLE_FASTCALL WordWrap_FindNonWhiteSpaceForward(const FableWordWrapWideChar*);
#else
extern unsigned (FABLE_FASTCALL *GetWidthW)(WordWrapCharacter);
const WordWrapCharacter* FABLE_FASTCALL WordWrap_FindNextLineW(const WordWrapCharacter*,unsigned,const WordWrapCharacter**);
const WordWrapCharacter* FABLE_FASTCALL WordWrap_FindNonWhiteSpaceForward(const WordWrapCharacter*);
#endif

#ifdef FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#ifdef _MSC_VER
// Inline-budget: wordwrap.obj keeps its three large character predicates out of line.
#define WORDWRAP_OUT_OF_LINE __declspec(noinline)
#else
#define WORDWRAP_OUT_OF_LINE
#endif

extern unsigned int g_uOption;             // 0x013CE760
#define WORDWRAP_IS_WHITE_SPACE(c) ((c) == 0x0009 || (c) == 0x000D || (c) == 0x0020 || (c) == 0x3000)

static WORDWRAP_OUT_OF_LINE bool IsNonBeginningChar(WordWrapCharacter ch)   // 0x00A0FE80
{
    if (!(g_uOption & 1))
        return false;
    return
        ch == 0xFF0C || ch == 0xFF0E || ch == 0xFF1A || ch == 0xFE30 || ch == 0xFE50 || ch == 0x00B7 || ch == 0xFE56 || ch == 0xFF5D ||
        ch == 0x300F || ch == 0xFE5C || ch == 0x201D || ch == 0x003A || ch == 0x005D || ch == 0x2022 || ch == 0x2027 || ch == 0x2026 ||
        ch == 0xFE51 || ch == 0xFE54 || ch == 0xFE57 || ch == 0x3011 || ch == 0x300D || ch == 0xFE5E || ch == 0x301E || ch == 0x003B ||
        ch == 0x007D || ch == 0xFF1B || ch == 0xFF01 || ch == 0xFE52 || ch == 0xFE55 || ch == 0x3015 || ch == 0x3009 || ch == 0xFE5A ||
        ch == 0x2019 || ch == 0x2032 || ch == 0x0025 || ch == 0x00B0 || ch == 0x2033 || ch == 0x2103 || ch == 0x300B || ch == 0xFF05 ||
        ch == 0xFF3D || ch == 0xFFE0 || ch == 0x2013 || ch == 0x2014 || ch == 0xFF61 || ch == 0xFF64 || ch == 0x3063 || ch == 0x3083 ||
        ch == 0x3085 || ch == 0x3087 || ch == 0x30C3 || ch == 0x30E3 || ch == 0x30E5 || ch == 0x30E7 || ch == 0x3041 || ch == 0x3043 ||
        ch == 0x3045 || ch == 0x3047 || ch == 0x3049 || ch == 0x308E || ch == 0x30A1 || ch == 0x30A3 || ch == 0x30A5 || ch == 0x30A7 ||
        ch == 0x30A9 || ch == 0x30EE || ch == 0x0022 || ch == 0x0021 || ch == 0x0029 || ch == 0x002C || ch == 0x002E || ch == 0x003F ||
        ch == 0x3001 || ch == 0x3002 || ch == 0x30FC || ch == 0xFF09 || ch == 0xFF1F || ch == 0xFF70 || ch == 0xFF9E || ch == 0xFF9F;
}

static WORDWRAP_OUT_OF_LINE bool IsNonEndingChar(WordWrapCharacter c)        // 0x00A10170
{
    if (!(g_uOption & 1))
        return false;
    return c == 0x3010 || c == 0x300C || c == 0xFE5D || c == 0x301D || c == 0x005B || c == 0x3014 || c == 0x3008
        || c == 0xFE59 || c == 0x2018 || c == 0x2035 || c == 0x007B || c == 0xFF5B || c == 0x300E || c == 0xFE5B
        || c == 0x201C || c == 0x005C || c == 0x0024 || c == 0xFFE1 || c == 0x300A || c == 0xFF04 || c == 0xFF3B
        || c == 0xFFE6 || c == 0xFFE5 || c == 0x0022 || c == 0x0028 || c == 0xFF08;
}

static WORDWRAP_OUT_OF_LINE bool IsEastAsianChar(WordWrapCharacter c)        // 0x00A10240
{
    if (g_uOption & 4) {
        if ((c >= 0x1100 && c <= 0x11FF) || (c >= 0x3130 && c <= 0x318F) || (c >= 0xAC00 && c <= 0xD7A3))
            return false;
    }
    return (c >= 0x1100 && c <= 0x11FF) || (c >= 0x3000 && c <= 0xD7AF) || (c >= 0xF900 && c <= 0xFAFF) || (c >= 0xFF00 && c <= 0xFFDC);
}

#if defined(FABLE_RETAIL_WORDWRAP_BREAK_OWNER_PASS33) || defined(FABLE_RETAIL_WORDWRAP_LOCAL_BREAK_PASS33)
// Opt-in for the four callers which expand the complete break test.
// The arguments here are pointer values without side effects.
#define WORDWRAP_BREAK_BETWEEN(text) \
    ((WORDWRAP_IS_WHITE_SPACE(*(text)) || \
     IsEastAsianChar(*(text)) || IsEastAsianChar((text)[-1])) && \
     !IsNonBeginningChar(*(text)) && !IsNonEndingChar((text)[-1]))
#define WORDWRAP_BREAK_AT(text,start) ((text)!=(start) && WORDWRAP_BREAK_BETWEEN(text))
#ifdef FABLE_RETAIL_WORDWRAP_BREAK_OWNER_PASS33
bool FABLE_FASTCALL WordWrap_CanBreakLineAt(const WordWrapCharacter* text, const WordWrapCharacter* start)
{
    if (text == start)
        return false;
    return WORDWRAP_BREAK_BETWEEN(text);
}
#endif
#else
inline bool FABLE_FASTCALL WordWrap_CanBreakLineAt(const WordWrapCharacter* text, const WordWrapCharacter* start)
{
    if (text == start)
        return false;
    return (WORDWRAP_IS_WHITE_SPACE(*text) || IsEastAsianChar(*text) || IsEastAsianChar(text[-1]))
        && !IsNonBeginningChar(*text) && !IsNonEndingChar(text[-1]);
}
#endif
#undef WORDWRAP_OUT_OF_LINE
#endif
#endif
#endif
