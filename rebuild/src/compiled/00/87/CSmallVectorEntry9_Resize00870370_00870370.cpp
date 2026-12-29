// CSmallVector<CThingComponentSet::CEntry, 8>::resize(long, const CThingComponentSet::CEntry&) -- a new array of the asked size, the old entries copied, the rest filled; a size of zero or less frees the array
// Leaf: ?resize@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXJABVCEntry@CThingComponentSet@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00870370. Flags: /O2 /Oy /Gr
// Name: both PDB name sets. The array new passes the element constructor 0x008702D0.
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "fable_string.h"
#include "engine/CThingComponentSet.h"
template void CSmallVector<CThingComponentSet::CEntry, 8>::resize(long, const CThingComponentSet::CEntry&);
