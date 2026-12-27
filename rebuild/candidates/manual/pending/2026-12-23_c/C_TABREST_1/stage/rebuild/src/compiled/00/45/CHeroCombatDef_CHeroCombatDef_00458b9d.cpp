// CHeroCombatDef::~CHeroCombatDef() -- destroy the members in reverse (the heavy-weapons stat package, the two POD vectors, the seven stat-weight maps), then the CParentDefClassBase part
// Leaf: ??1CHeroCombatDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458B9D, length 124 bytes. Size-optimised def module (`#pragma optimize("s", on)`:
// `pop ecx` after each free).
// Label correction: catalogued as CTCAssassinRush::FinishMove (propagated). The only caller is 0x00458B84 inside the deleting
// destructor 0x00458B81, which sits right after CHeroCombatDef's slot-20 Sizeof 0x00458B7B (`mov eax,148h`, vtable 0x01234CF4);
// no vtable store of its own (def destructors run with the base's).
// Callees: the tree destructor of map<EHeroTrainableStatType, long> 0x00451763 (HeavyWeapons), free 0x00BFEA14 (the two vectors), the tree destructor of
//   map<EHeroTrainableStatType, float> 0x004517A4 (seven times), CParentDefClassBase::~CParentDefClassBase 0x00430300 (tail jump). The destructors of the maps, of
//   CHeroAbilityStatPackage and of CHeroAbilityStatWeight are expanded here.
// Naming (kit C_TABREST_1, 2026-12-26): 0x00451763 and 0x004517A4 were bound as ??1CHeroAbilityStatPackage and ??1CHeroAbilityStatWeight.
// Shape: the compiler's own destructor (both PDBs mark it compiler-generated), so no class table is stored; it is written where it is called first, here for size.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER            // CHeroAbilityStatWeight with its map member
#define FABLE_RETAIL_FIRE_RANGED_WEAPON               // the complete class
#define FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/CHeroCombatDef.h"

namespace {   // Fidelity: scaffolding, not retail
void EmitHeroCombatDefDestructor(CHeroCombatDef* definition) { definition->CHeroCombatDef::~CHeroCombatDef(); }
}
