// CHeroCombatDef::CHeroCombatDef() -- the base, the class table, the ranges, the seven stat weightings, the two vectors and the stat package
// Leaf: ??0CHeroCombatDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458AA7, 212 bytes, thiscall, plain `ret`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. The class table 0x01234CF4 (RTTI .?AVCHeroCombatDef@@) that it stores proves the class.
// Callees: CParentDefClassBase() 0x00430370, map<EHeroTrainableStatType, float>() 0x0045326D (seven times), map<EHeroTrainableStatType, long>() 0x0045324F. The
//   constructors of CFloatRange, CHeroAbilityStatWeight, CHeroAbilityStatPackage and of the two vectors are expanded.
// The class records of Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Model: the shared engine/CHeroCombatDef.h; the class table has the 25 slots of Fable.exe.
// This object also gives the copies of 0x00458B81 (deleting destructor), 0x0045368C, 0x00453698, 0x00453687 and 0x004536A4 (the two stat classes).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER            // CHeroAbilityStatWeight with its map member
#define FABLE_RETAIL_FIRE_RANGED_WEAPON               // the complete class
#define FABLE_RETAIL_CFLOATRANGE_ORIGINAL_CTOR_PASS22
#define FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_CTOR
#define FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30   // the map constructors 0x0045326D and 0x0045324F are called
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#pragma optimize("s", on)
#include "engine/CHeroCombatDef.h"

namespace {
void ConstructOne(CHeroCombatDef* definition) { definition->CHeroCombatDef::CHeroCombatDef(); }
}
