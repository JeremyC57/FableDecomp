// Leaf: ?FindNonWhiteSpaceBackward@@YIPBGPBG0@Z
// Flags: /O2 /Oy /W3
// Wordwrap.obj, FableWin stream 1258. The shared header uses the tree's unsigned-short ABI.
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"

static const WordWrapCharacter* FABLE_FASTCALL FindNonWhiteSpaceBackward(
    const WordWrapCharacter* text, const WordWrapCharacter* start)
{
    while (text>=start && (*text==9 || *text==13 || *text==32 || *text==0x3000 || *text==10))
        --text;
    return text>=start ? text : 0;
}

// Fidelity: scaffolding, not retail. Keep this file-local search.
namespace {
    typedef const WordWrapCharacter* (FABLE_FASTCALL *Search)(const WordWrapCharacter*,const WordWrapCharacter*);
    template<class Fn> Fn GetSearch() { return &FindNonWhiteSpaceBackward; }
    template Search GetSearch<Search>();
}
