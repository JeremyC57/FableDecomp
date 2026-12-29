// CSmallVector<CThingComponentSet::CEntry, 8>::push_back(const CEntry& entry) -- grow the vector by one default entry and overwrite it with the given one
// Leaf: ?push_back@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXABVCEntry@CThingComponentSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00870480, 82 bytes (+ int3 padding).
// Callees: CSmallVector<CThingComponentSet::CEntry, 8>::resize(long n, const CEntry& fill) @ 0x00870370 (the manifest label
//          names the CANavQuadTreeNode instantiation; propagated).
// Layout: PDB CThingComponentSet = Entries (CSmallVector<CEntry,8>: Start pointer +0, signed char Size +4);
//   CEntry is 9 bytes (Name CDefString +0, DriverType +4, Override +8; the element stride is 9: `lea edx,[eax+eax*8]`),
//   the class comes from engine/CThingComponentSet.h, the vector from engine/CSmallVector.h.
// The default constructor of CEntry stands in the class (FableWin.pdb: thing_component_set.hpp line 22), so this file emits it for its row 0x008702D0.
// Shape: the fill value is a default CEntry temporary in the frame (DriverType/Override zeroed before the argument
//   pushes, Name's -1 after them); the new last element (`Start + Size*9 - 9`) is assigned memberwise.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK
#include "engine/CThingComponentSet.h"
inline CThingComponentSet::CEntry::CEntry() : DriverType(0), Override(false) { }
template void CSmallVector<CThingComponentSet::CEntry, 8>::push_back(const CThingComponentSet::CEntry&);
