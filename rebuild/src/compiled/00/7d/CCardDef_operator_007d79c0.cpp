// CCardDef::operator=(const CCardDef& other) -- copy a card def: the def-class base, the instantiation name, the sub-def map, then CardName and CardVal
// Leaf: ??4CCardDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D79C0, length 63 bytes (`ret 4`, returns `this`). No retail reference (an unreferenced
//   COMDAT the def TU kept).
// Identity (respelled from CRegionScriptDef::operator=, main ruling 2026-12-19): the FableWin CCardDef trio ~CCardDef 0x007D7950 /
//   operator= 0x007D79C0 / CCardDef() 0x007D7A00 (labels_chunk660); Ego_r CCardDef is 72 bytes, the parent def base plus exactly two longs
//   (CardName, CardVal), which is what this body copies. ??4CCardDef@@QAEAAV0@ABV0@@Z is in the PDB name sets. The real
//   CRegionScriptDef::operator= is 0x00F29F70 (four longs, FableWin register_defs.obj, the tail jump of CRegionScriptDef::Copy).
// Callees: CDefClassBase::operator= @ 0x00431F10 (out of line), the SubDefInfoMap vector's operator= @ 0x00431F90.
// Shape: the class's implicit assignment (engine/CCardDef.h declares none), a pick-any COMDAT: CParentDefClassBase's implicit assignment
//   is inlined (FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN, the NUISystem::CUIDef::operator= 0x00631720 opt-ins): the out-of-line base call, the name
//   word (loaded before the map's address arithmetic, stored after), then CVectorMap's assignment through ebx/ebp (vector operator=, the
//   sorted byte), then the two longs. Same bytes as the earlier local model.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CCardDef.h"

namespace {
// Fidelity: scaffolding, not retail: the address of the implicit operator=, so this TU emits it as a pick-any COMDAT (the 0x0067C490 pattern).
// Internal to this TU.
typedef CCardDef& (CCardDef::*TCardDefAssign)(const CCardDef&);
TCardDefAssign ReferenceCardDefAssign()
{
    return &CCardDef::operator=;
}
}
