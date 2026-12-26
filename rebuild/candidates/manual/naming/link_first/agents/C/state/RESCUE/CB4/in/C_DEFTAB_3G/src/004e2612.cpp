// CWeaponDef::CWeaponDef() -- weapon definition default constructor: base sub-def, then every member with a constructor
// Leaf: ??0CWeaponDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2612, 164 bytes.
// Name: Ego_r.pdb 0x00500A94, FableWin.pdb 0x01BA5173. It stores the class table 0x0124291C (RTTI name CWeaponDef).
// Class: engine/CWeaponDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004E3D15, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind the headers of the bases, whose inline functions keep the command line's setting, and before
//   engine/CObjectAugmentationParticleSet.h, whose constructor this unit also writes as a copy of its own, equal to 0x004E9627.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_CWEAPONDEF_RELOADSPEEDRANGE
#define FABLE_RETAIL_CFLOATRANGE_ORIGINAL_CTOR_PASS22
#define FABLE_RETAIL_WEAPON_ARROW_TRAIL_PASS26
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CTOR
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
#define FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#define FABLE_RETAIL_CWEAPONDEF_FLOURISHPARTICLES
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_COBJECTAUGMENTATIONPARTICLESET_INLINE_CTOR
#define FABLE_RETAIL_CWEAPONDEF_ALLOC
#define FABLE_RETAIL_CWEAPONDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CDefString.h"
#include "engine/CFloatRange.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CObjectAugmentationParticleSet.h"
#include "engine/CWeaponDef.h"

CWeaponDef::CWeaponDef()
{
}
