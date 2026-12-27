// CCreatureDef::CCreatureDef() -- the creature definition's default constructor: the def-class root, four empty counted pointers, the empty vectors and maps, BattleCrySound = -1 and the zero range, then the wound morphs, the random appearance morph, the expressions and the stats, each built new
// Leaf: ??0CCreatureDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006765A0, length 381 bytes (+ int3 padding), plain `ret`. Class tables: CCreatureDef 0x0125B43C and,
//   for the stats object that it builds, CCreatureStatsDef 0x012321AC (both with RTTI).
// Callees: CResource::CResource 0x009FBEC0 (the def root's base, twice), malloc 0x00BFEA0E (the two STLport map header nodes, 24 bytes each),
//   operator new 0x00BFEA1A (0x10 CWoundMorphs, 0x3C CRandomAppearanceMorph, 0x10 CExpressionSet, 0x48 CCreatureStatsDef),
//   CRandomAppearanceMorph::CRandomAppearanceMorph 0x0086C4D0, CCountedPointer<T>::Reset(T*) 0x00675060 (CWoundMorphs), 0x00676840
//   (CRandomAppearanceMorph), 0x006750D0 (CExpressionSet), 0x00673500 (CCreatureStatsDef).
// The destructor 0x006768F0 and the deleting destructor 0x006768D0 stand in a file of their own.
// Shape: the constructors of CDefClassBase and CSubDefClassBase are expanded over the called CResource constructor; so is the implicit
//   constructor of CCreatureStatsDef (both PDBs mark it compiler-generated); each Reset argument is a null-checked `new`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCREATURESTATSDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CCREATURESTATSDEF_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREDEF_DTOR
#define FABLE_RETAIL_CFLOATRANGE_ORIGINAL_CTOR_PASS22
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_CREATURE_FULL_TYPES_PASS22
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/CWoundMorphs.h"
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CExpressionSet.h"

// The deleting destructor of the stats is written by the compiler where the class is first built. Fable.exe has it from the file of
//   CCreatureStatsDef::Alloc 0x0044F8EB, which is compiled for size (0x0044F90F: `pop ecx`); built here first in that mode, the copy is the same.
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail
CDefClassBase* BuildCreatureStats() { return new CCreatureStatsDef; }
}
#pragma optimize("", on)

// The destructor of the stat weights is written by the compiler where it is first used. Fable.exe has it from a file that is compiled for
//   size (0x00453687: a jump to the destructor of its tree); built here first in that mode, the copy is the same.
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail
void DestroyStatWeight(CHeroAbilityStatWeight* weight) { weight->CHeroAbilityStatWeight::~CHeroAbilityStatWeight(); }
}
#pragma optimize("", on)

CCreatureDef::CCreatureDef()
{
    PWoundMorphs.Reset(new CWoundMorphs());
    PRandomAppearanceMorph.Reset(new CRandomAppearanceMorph());
    PExpressions.Reset(new CExpressionSet());
    PStats.Reset(new CCreatureStatsDef());
}

#pragma optimize("s", on)   // the map members that VC7.1 writes at the end of the file have the size form in Fable.exe (0x00430022, 0x0043020A, 0x004506ED)
