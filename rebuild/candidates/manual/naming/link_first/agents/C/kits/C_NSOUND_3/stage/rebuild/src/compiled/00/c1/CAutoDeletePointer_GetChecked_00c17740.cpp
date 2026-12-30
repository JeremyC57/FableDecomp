// Leaf: ?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ
// PKCAutoDelete<CBankData>::GetChecked() -- libpk's owner of one heap object: report an empty owner ("Should have checked first..."), return the object
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C17740, 186 bytes (+ int3 padding), thiscall, plain `ret`, EH frame (handler 0x01211EA8).
// Identity (descriptive; libpk is in no PDB and has no RTTI): the trace string names libpk\PKCAutoDelete.h line 32, and libpk names a class after its file. Both
//   callers, 0x00C17400 and 0x00C17940, own a CBankData. 0x00C09920 has the same body for another type.
// Body: the shared libpk/PKCAutoDelete.h.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#include "libpk/PKCAutoDelete.h"
struct CBankData;
template CBankData* PKCAutoDelete<CBankData>::GetChecked();
