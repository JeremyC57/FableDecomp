// Flags: /O2 /Oy /W3
// Leaf: ?WordWrap_FindNextLineW@@YIPB_WPB_WIPAPB_W@Z
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_ENTRY_NATIVE_PASS33
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#define FABLE_RETAIL_WORDWRAP_LOCAL_BREAK_PASS33
#include "engine/WordWrap.h"
static const WordWrapCharacter* FABLE_FASTCALL FindNonWhiteSpaceBackward(const WordWrapCharacter* text, const WordWrapCharacter* start)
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
        *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(FindNonWhiteSpaceBackward(p,text));
        return reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceForward(p+1));
    }
    if (*p==10) ++p;
    if (width<=maxWidth) {
        *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(FindNonWhiteSpaceBackward(p-1,text));
        if (p-1>=text && p[-1]==10) return reinterpret_cast<const FableWordWrapWideChar*>(p);
        return *p ? reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceForward(p)) : 0;
    }
    const WordWrapCharacter* startOfOverflow=p;
    while (p>text) {
        if (WORDWRAP_IS_WHITE_SPACE(*p)) {
            *lineEnd=reinterpret_cast<const FableWordWrapWideChar*>(FindNonWhiteSpaceBackward(p,text));
            if (!*lineEnd) return reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceForward(p+1));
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
    return reinterpret_cast<const FableWordWrapWideChar*>(WordWrap_FindNonWhiteSpaceForward(p));
}
