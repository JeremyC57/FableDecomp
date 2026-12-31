// CHeroCombatDef::operator=(const CHeroCombatDef&) -- the memberwise assignment, in the order of the members
// Leaf: ??4CHeroCombatDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461F7C, 621 bytes, thiscall, `ret 4`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. Its only reference is the jump of Copy 0x00461F77 (slot 19 of the class table 0x01234CF4).
// Callees: CParentDefClassBase::operator= 0x00431ED0, the tree assignments of map<EHeroTrainableStatType, float> 0x0046230E (seven times) and of
//   map<EHeroTrainableStatType, long> 0x004621E9, vector<long>::operator= 0x00454886 and vector<float>::operator= 0x0045EC52. The assignments of the two stat
//   classes around their maps are expanded.
// Copies: the assignment of CHeroAbilityStatWeight also stays in this object, 18 bytes, and nothing refers to it. It calls the tree's assignment 0x0046230E and is not that function.
// The class records of Ego_r.pdb and FableWin.pdb mark the assignment compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Model: the shared engine/CHeroCombatDef.h, compiled for size.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER            // CHeroAbilityStatWeight with its map member
#define FABLE_RETAIL_FIRE_RANGED_WEAPON               // the complete class
#define FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN               // the vector assignments 0x00454886 and 0x0045EC52 are called
#pragma optimize("s", on)
#include "engine/CHeroCombatDef.h"

namespace {
void AssignOne(CHeroCombatDef& to, const CHeroCombatDef& from) { to = from; }
}
