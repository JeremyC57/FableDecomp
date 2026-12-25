// CFeatDef::CFeatDef() -- the default constructor: the six CDefString members start at -1 (no string), nothing else is set
// Leaf: ??0CFeatDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F344C0, 39 bytes, thiscall, plain `ret`. Name: FableWin.pdb. The class table 0x012FB778 is that of CFeatDef
//   (its slots 0x00F2D300, 0x00F2D680, 0x00F2D2F0 and 0x00F2D330 are landed members of CFeatDef).
// Callee: CDefClassBase::CDefClassBase 0x0042D9E0; the constructor of CSubDefClassBase is expanded.
// Shape: the six CDefString constructors (+0x28 FeatName, +0x2c Verb, +0x40 ItemReward, +0x54 GF_FromRegion, +0x58 GF_ToRegion, +0x60 CO_ItemName)
//   store -1 from one register; the plain members between them stay uninitialised.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CFeatDef.h"
CFeatDef::CFeatDef()
{
}

// Inline-budget: Fable.exe calls the constructor of CDefClassBase above and expands it in 0x0044C0C0, the constructor of CSubDefClassBase, whose copy this
// object writes too. The body (0x0042D9E0, as in engine/CDefClassBase.h) therefore stands behind the function.
inline CDefClassBase::CDefClassBase() : PDefManager(0), Setup(0), Template(0), DefaultValsApplied(0) { }
