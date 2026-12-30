// CStringParser::CStringParser(const CStringParser&) -- the implicit copy constructor: copies the text pointer, base line, both strings, the comment list, the error callback and the cursor position
// Leaf: ??0CStringParser@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046381B, 86 bytes. Callees: CCharString::CCharString(const CCharString&)
// @ 0x0099EC30 (twice), the comment list's copy constructor @ 0x00463871 (manifest "CEngineSceneGrid_InitFromCell" is
// propagated).
// Layout: retail CStringParser is 0x28 bytes, not the PDB's 0x30: the comment list is ONE word (STLport), so ErrorCallback sits at
// +0x18 and CursorPos (InQuotes, StringPos, Line) at +0x1C; engine/CStringParser.h (FABLE_RETAIL_CSTRINGPARSER) has these offsets.
// The class stands above the size pragma: its implicit destructor 0x004047A0 and ??_G 0x004047D0 are SPEED in Fable.exe.
// Shape: CBaseClass's copy is inline and empty (its dead vtable store dropped), so the derived vtable is stored first; the
// scalar words all go through eax and the 12-byte POD CCursorPos is a `movsd` block copy, which is the size-optimised
// TU (odd address): #pragma optimize("s", on). Written as the explicit memberwise copy constructor.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30      // the comment list's ~_List_base 0x004046B0 is called, not expanded
#include <new>
#include "engine/CStringParser.h"
namespace std { template<> list<CStringParserCommentBoundaries>::list(const list<CStringParserCommentBoundaries>&); }   // 0x00463871, called

namespace {
// Fidelity: scaffolding, not retail: names ~CStringParser outside the class table first; VC7.1 then expands it into the ??_G copy, as
// Fable.exe has it (0x004047D0). Internal to this unit; never called.
template <class T> void ReferenceDestructor(T& object) { object.T::~T(); }
template void ReferenceDestructor<CStringParser>(CStringParser&);
// The same: the base copy's class table (and its ??_G 0x004371F0) takes the mode of the first use, SPEED in Fable.exe.
inline void ReferenceBaseCopy(CBaseClass* where, const CBaseClass& other) { new (where) CBaseClass(other); }
}

#pragma optimize("s", on)
CStringParser::CStringParser(const CStringParser& other)
    : CBaseClass(other),
      String(other.String),
      BaseLineOffset(other.BaseLineOffset),
      Filename(other.Filename),
      TempCharString(other.TempCharString),
      Comments(other.Comments),
      ErrorCallback(other.ErrorCallback),
      CursorPos(other.CursorPos)
{
}