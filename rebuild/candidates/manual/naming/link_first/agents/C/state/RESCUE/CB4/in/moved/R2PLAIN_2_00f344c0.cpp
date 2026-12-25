// CFeatDef::CFeatDef() -- the default constructor: the six CDefString members start at -1 (no string), nothing else is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F344C0, length 39 bytes.
// Leaf: ??0CFeatDef@@QAE@XZ
// Name: Ego_r.pdb / FableWin.pdb. The table 0x012FB778 is CFeatDef's (0x00F2D300, 0x00F2D680, 0x00F2D2F0, 0x00F2D330 stand in it).
// Callee: CDefClassBase::CDefClassBase @ 0x0042D9E0 (CSubDefClassBase's constructor is expanded).
// Shape: the six CDefString constructors (+0x28 FeatName, +0x2c Verb, +0x40 ItemReward, +0x54 GF_FromRegion, +0x58 GF_ToRegion,
// +0x60 CO_ItemName) store -1 from one register; the plain members between them stay uninitialised.
// Pick-any: ??0CSubDefClassBase@@QAE@XZ, unreferenced, the expanded constructor as in 0x00F336F0 (its home 0x0044C0C0 has CDefClassBase's body too); PK_DEBT.tsv books it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CFeatDef.h"

CFeatDef::CFeatDef()
{
}
