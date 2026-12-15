// WordWrap_FindNextLineW(const wchar_t* input, unsigned maxWidth, const wchar_t** lineEnd) -- measure the next line of wide text against maxWidth through the GetWidthW callback; set *lineEnd to its last visible character and return the start of the following line (null at the end)
// Leaf: ?WordWrap_FindNextLineW@@YIPB_WPB_WIPAPB_W@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A10390, 458 bytes (DirectX-sample wordwrap.obj, __fastcall). Codex pass 33 row.
// Callees: WordWrap_FindNonWhiteSpaceBackward 0x00A10350 and WordWrap_FindNonWhiteSpaceForward 0x00A10310 (landed spellings; 0x00A10310 native wide, Ego_r / FableWin, kit g67), the
//   three out-of-line character predicates 0x00A0FE80 / 0x00A10170 / 0x00A10240 (engine/WordWrap.h), the width callback GetWidthW 0x013CE758.
// Pass 33 kit g50: the file-local backward scan carries the landed spelling of 0x00A10350 (one address, one name; the Codex row named it
//   FindNonWhiteSpaceBackward). It stays a same-TU static: wordwrap.obj holds both functions, and an external declaration instead makes
//   VC7.1 /O2 hang on this TU (measured, 150 s timeout).
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_ENTRY_NATIVE_PASS33
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#define FABLE_RETAIL_WORDWRAP_LOCAL_BREAK_PASS33
#include "engine/WordWrap.h"
static const WordWrapCharacter* FABLE_FASTCALL WordWrap_FindNonWhiteSpaceBackward(const WordWrapCharacter* text, const WordWrapCharacter* start)
{
    while (text >= start && (WORDWRAP_IS_WHITE_SPACE(*text) || *text == 0x000A))
        --text;
    return text >= start ? text : 0;
}

const FableWordWrapWideChar* FABLE_FASTCALL WordWrap_FindNextLineW(const FableWordWrapWideChar* input,unsigned maxWidth,const FableWordWrapWideChar** lineEnd)
{
    const WordWrapCharacter* text=reinterpret_cast<const WordWrapCharacter*>(input);
    if (!GetWidthW || !text || !*text) {
        *lineEnd=0;
        return 0;
    }
    const WordWrapCharacter* p=text;
    unsigned width=0;
    for (; *p && *p!=10; ++p) {
        width+=GetWidthW(*p);
        if (width>maxWidth) break;
    }
    if (text==p) {
        *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceBackward(p,text));
        return WordWrap_FindNonWhiteSpaceForward(reinterpret_cast<const FableWordWrapWideChar*>(p+1));
    }
    if (*p==10) ++p;
    if (width<=maxWidth) {
        *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceBackward(p-1,text));
        if (p-1>=text && p[-1]==10) return reinterpret_cast<const FableWordWrapWideChar*>(p);
        return *p ? WordWrap_FindNonWhiteSpaceForward(reinterpret_cast<const FableWordWrapWideChar*>(p)) : 0;
    }
    const WordWrapCharacter* startOfOverflow=p;
    while (p>text) {
        if (WORDWRAP_IS_WHITE_SPACE(*p)) {
            *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceBackward(p,text));
            if (!*lineEnd) return WordWrap_FindNonWhiteSpaceForward(reinterpret_cast<const FableWordWrapWideChar*>(p+1));
            p=reinterpret_cast<const WordWrapCharacter*>(*lineEnd)+1;
        }
        bool canBreak = WORDWRAP_BREAK_AT(p,text);
        if (canBreak) break;
        --p;
    }
    if (p<=text) {
        *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(startOfOverflow-1);
        return reinterpret_cast<const FableWordWrapWideChar*>(startOfOverflow);
    }
    *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(p-1);
    return WordWrap_FindNonWhiteSpaceForward(reinterpret_cast<const FableWordWrapWideChar*>(p));
}
