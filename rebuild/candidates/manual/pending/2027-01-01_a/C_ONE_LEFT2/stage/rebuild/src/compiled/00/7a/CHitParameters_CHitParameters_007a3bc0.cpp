// CHitParameters::CHitParameters() -- default hit parameters: undirected, blockable, plays the hit response, moves the target back and spawns both hit effects; empty damage map and augmentation list, no hit location, material, attacker or weapon
// Leaf: ??0CHitParameters@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A3BC0, 154 bytes (+ int3 padding to 160), __fastcall, plain `ret`.
// Identity: Ego_r.pdb `??0CHitParameters@@QAE@XZ` sits straight after CTCWillLightning's ??_G, as this code follows the
//   retail lightning block; the member stores are the PDB CHitParameters layout (the landed 3-argument ctor 0x0087FF60
//   has the same field order with Blockable false). 13 callers (hit builders for spells, melee and projectiles). The
//   catalog's "CWound_Constructor" is wrong (Ego_r CWound is 68 bytes: CEntry, Duration, decal ids).
// Callees: malloc 0x00BFEA0E (the 0x18-byte map header node), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10
//   (x2; then the CIntelligentPointer<CThing> vtable 0x01238C6C).
// Layout: Ego_r.pdb CHitParameters with the retail 12-byte STLport map: Localised +0, Directional +1, Position +2 / Direction
//   +0x0e (pack(1) C3DVectors, left uninitialised), KnockDown +0x1a .. CauseRecoil +0x28, ShotBuildupTime +0x2c, DamageMap
//   +0x30 (map<EDamageAttribute, float>: header, count, comparator), Augmentations +0x3c (STLport vector: start, finish,
//   end of storage), PHitLocation +0x48, PHitMaterialDef +0x4c (CDefPointer, null), PThingHitting +0x50, PWeapon +0x58.
// Class: engine/CHitParameters.h with its real member types.
// Shape: member-initialiser list in declaration order with one zero register (ebx) and al = 1 for the true flags;
//   ShotBuildupTime 0.0f stored from ebx; the inlined STLport map ctor (`_M_header(0)`, malloc, count 0, colour /
//   parent / left / right through re-reads of the header word) and vector ctor; the two intelligent pointers default.
// Label correction: catalogued as `CWound_Constructor`; the body is CHitParameters::CHitParameters().
// Pick-any: ??0?$_Rb_tree_base@U?$pair@$$CBW4EDamageAttribute@@M@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@1@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x006DBFE0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
// Pick-any: ??0?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@QAE@ABU?$less@W4EDamageAttribute@@@1@ABV?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@1@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x006DBFE0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_DAMAGEMAP
#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "fable_compiler.h"
#include <stddef.h>
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CMaterialDef.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CHitParameters.h"
CHitParameters::CHitParameters()
    : Localised(false), Directional(false), KnockDown(false), Decapitate(false), Blockable(true), Flourish(false),
      EpicSpell(false), BlockCounter(false), PlayHitResponse(true), PlayHitResponseOverrideSet(false), MoveBack(true),
      CreateParticleEffectOnHit(true), CreateDustParticleEffectOnHit(true), GuaranteeHit(false), Blocked(false),
      HitNegated(false), CauseRecoil(false), ShotBuildupTime(0.0f), PHitLocation(0)
{
}
