// Leaf: ?WordWrap_FindNextLineW@@YIPBGPBGIPAPBG@Z
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#include "engine/WordWrap.h"
static const WordWrapCharacter* FABLE_FASTCALL FindNonWhiteSpaceBackward(const WordWrapCharacter* text, const WordWrapCharacter* start)
{
    while (text >= start && (WORDWRAP_IS_WHITE_SPACE(*text) || *text == 0x000A))
        --text;
    return text >= start ? text : 0;
}

const WordWrapCharacter* FABLE_FASTCALL WordWrap_FindNextLineW(const WordWrapCharacter* text,unsigned maxWidth,const WordWrapCharacter** lineEnd)
{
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
        *lineEnd=FindNonWhiteSpaceBackward(p,text);
        return WordWrap_FindNonWhiteSpaceForward(p+1);
    }
    if (*p==10) ++p;
    if (width<=maxWidth) {
        *lineEnd=FindNonWhiteSpaceBackward(p-1,text);
        if (p-1>=text && p[-1]==10) return p;
        return *p ? WordWrap_FindNonWhiteSpaceForward(p) : 0;
    }
    const WordWrapCharacter* startOfOverflow=p;
    while (p>text) {
        if (WORDWRAP_IS_WHITE_SPACE(*p)) {
            *lineEnd=FindNonWhiteSpaceBackward(p,text);
            if (!*lineEnd) return WordWrap_FindNonWhiteSpaceForward(p+1);
            p=*lineEnd+1;
        }
        if (WordWrap_CanBreakLineAt(p,text)) break;
        --p;
    }
    if (p<=text) {
        *lineEnd=startOfOverflow-1;
        return startOfOverflow;
    }
    *lineEnd=p-1;
    return WordWrap_FindNonWhiteSpaceForward(p);
}
