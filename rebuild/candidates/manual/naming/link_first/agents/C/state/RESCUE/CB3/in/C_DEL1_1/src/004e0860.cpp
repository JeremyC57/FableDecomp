// CExperienceDef::CExperienceDef() -- the CSubDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0CExperienceDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0860, 42 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01242104 (RTTI .?AVCExperienceDef@@ : CSubDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0CExperienceDef@@QAE@XZ; the constructed members are the Ego_r.pdb CExperienceDef members at their retail offsets (retail = Ego_r.pdb .. - 8).
// Callees: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0, map<long, float>() 0x004DF956 (ParticleScalesPerExperiencePoints +0x2C, LifeTimeForDistanceThresholds +0x44), map<long, long>() 0x004DF86C (PickupParticleEffectsPerExperiencePoints +0x38).
// Shape (family K090, representative 0x0044C3AA): the implicit-style default constructor: base call, vtable store, the
//   members' out-of-line default constructors in declaration order; the POD members stay uninitialised.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_CEXPERIENCEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#include "engine/CExperienceDef.h"
#pragma optimize("s", on)   // this module is compiled for size: the deleting destructor ends in `pop ecx`

CExperienceDef::CExperienceDef()
{
}
