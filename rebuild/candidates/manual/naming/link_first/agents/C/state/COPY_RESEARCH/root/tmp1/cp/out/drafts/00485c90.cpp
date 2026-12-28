// CStringParser::CStringParser() -- default constructor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00485C90, length 66 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CCharString::CCharString() @ 0x0099E4B0 twice (+0xc,
// +0x10), malloc @ 0x00BFEA0E (the list head node, 16 bytes, self-linked next/prev).
// Vtable 0x0122D874 is CStringParser (rtti-vtables.tsv). Comments (+0x14) is the STLport list<CStringParserCommentBoundaries>: its
// constructor zeroes the head pointer, allocates the head node, links it to itself and stores it (the `add esp,4` lands before the
// final store); String (+0x4) is assigned in the body afterwards.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30      // the comment list's ~_List_base 0x004046B0 is called, not expanded
#include "engine/CStringParser.h"

namespace {
// Fidelity: scaffolding, not retail: names ~CStringParser outside the class table first; VC7.1 then expands it into the ??_G copy, as
// Fable.exe has it (0x004047D0). Internal to this unit; never called.
template <class T> void ReferenceDestructor(T& object) { object.T::~T(); }
template void ReferenceDestructor<CStringParser>(CStringParser&);
}

CStringParser::CStringParser()
{
    String = 0;
}
