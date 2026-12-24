// CBankCreatorException::CBankCreatorException(const CCharString& error_text) -- an exception with an error text and no entry symbol
// Leaf: ??0CBankCreatorException@@QAE@ABVCCharString@@@Z
// Retail: Fable.exe @ 0x009CB910, 27 bytes, `ret 4`: the default constructor on EntrySymbol +0, the copy constructor on ErrorText +4.
// Name: FableWin.pdb 0x02F72920; both PDBs give the class (8 bytes: EntrySymbol, ErrorText) and this constructor. It stands between the
//   two-string constructor 0x009CB8F0 and GetText 0x009CB930, both landed. The earlier label AddCombinationBlend was wrong.
// Home: the header has the body inline, because retail expands it at 0x009CE630 (CBankFile::AddEntryMultipleFiles); this is its COMDAT copy.
// Callees: CCharString::CCharString() @ 0x0099E4B0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKCREATOREXCEPTION_TEXT_CTOR
#include <new>
#include "engine/CBankCreatorException.h"

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline constructor out. Internal to this TU, never called.
void EmitConstructor(void* where, const CCharString& error_text) { new (where) CBankCreatorException(error_text); }
}
