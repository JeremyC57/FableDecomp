// CTCDExplosion::CTCDExplosion(CThing&) -- explosion driver constructor: zero radii, no life timer / ring (-1), an armed trigger and empty emitter / hit lists
// Leaf: ??0CTCDExplosion@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E30E7, 93 bytes. Manifest label "CTCHeroRangedAttacks::CTCHeroRangedAttacks"
// is propagated from an unrelated body: the vtable stored is CTCDExplosion's (0x01242A54, rtti-vtables.tsv) and the
// stores follow CTCDExplosion's PDB members; single caller 0x004E3EBA (the CTCDExplosion factory).
// Callee: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200.
//
// Shape: a size-optimised TU (`push dword ptr [esp+8]` pass-through, `or dword ptr [..],-1`). DamageRadius /
// PhysicsRadius (+0x0C/+0x10, `fldz ; fstp`) and ExplosionLifeTimer (+0x1C, -1) are plain initialisers scheduled
// above the vtable store; MaxDamage, FireDamage, StartPos and EndPos are left alone. After the vtable store come the
// def pointer (+0x38), the two flags (+0x3C false, +0x3D true), the Emitters vector (+0x40), the evolution timer / ring
// (+0x4C 0, +0x50 -1) and the three thing vectors (+0x54/+0x60/+0x6C).
// Layout: retail vectors are 12 bytes (PDB 16), so everything after Emitters sits 4..16 bytes below the PDB offsets
// (ExplosionEvolutionTimer +0x4C vs PDB +0x50).
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#define FABLE_RETAIL_VT_CTCDEXPLOSION
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingGameObject;
#include "engine/CTCDExplosion.h"
#pragma optimize("s", on)

CTCDExplosion::CTCDExplosion(CThing& parent)
    : CTCDriverBase(parent),
      DamageRadius(0.0f), PhysicsRadius(0.0f), ExplosionLifeTimer(-1),
      CreatedEmitter(false), NeedToTriggerExplosion(true),
      ExplosionEvolutionTimer(0), CurrentExplosionRing(-1)
{
}
