// CHitParameters::CHitParameters(CHitLocation* hitLocation, CThing* thingHitting, CThing* weapon, const C3DVector& position, const C3DVector& direction, bool knockDown, bool blockable, bool flourish, bool blockCounter) -- a localised, directional hit: position/direction copied, the four caller flags, play-response / move-back / particle defaults, empty damage map and augmentation list, the hit location, no material, the hitting thing and weapon pointers
// Leaf: ??0CHitParameters@@QAE@PAVCHitLocation@NHitLocations@@PAVCThing@@1ABVC3DVector@@2_N333@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789238, 178 bytes, `ret 24h` (nine arguments).
// Callees: map<EDamageAttribute, float>::map() @ 0x00453554 (out of line; the propagated label "CopyBackBufferToTexture"
//   is wrong), CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) @ 0x004A96F0 (x2).
// Layout (Ego_r.pdb CHitParameters names; retail 0x60 bytes, the map and the vector 12 bytes instead of 16):
//   Localised +0, Directional +1, Position +2, Direction +0x0e, KnockDown..CauseRecoil +0x1a..+0x28, ShotBuildupTime
//   +0x2c, DamageMap +0x30, Augmentations +0x3c, PHitLocation +0x48, PHitMaterialDef +0x4c, PThingHitting +0x50,
//   PWeapon +0x58. The vectors sit at the unaligned +2/+0x0e, so the record is `#pragma pack(1)` with an explicit pad
//   before ShotBuildupTime.
// Shape: every member is an initialiser in declaration order; the float zero is `fldz ; fstp`, the byte constants are
//   immediates or the shared `bl` zero, the vector is three null words, the intelligent pointers are out-of-line ctors.
// Form: the inline body of engine/CHitParameters.h (opt-in FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR_BODY), as 0x007C3220 compiles it: size
//   optimisation with a frame pointer (`push dword ptr [ebp+0Ch]`, the zero through fldz).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR_BODY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EDamageAttribute.h"
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
#include "engine/CHitParameters.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
inline void* operator new(unsigned int, CHitParameters* where) { return where; }
namespace {
// Fidelity: scaffolding, not retail. Makes the compiler emit the constructor.
void EmitHitParameters(CHitParameters* where, const C3DVector& vector) { new (where) CHitParameters(0, 0, 0, vector, vector, false, false, false, false); }
}
