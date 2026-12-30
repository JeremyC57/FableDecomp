// NCreatureMode::CModeDragonFireBeam::StartBeamEffect() -- once: find the dragon's mouth dummy, look up the BEAM_ATTACK effect in the owner's special-effects def, create it at the mouth into PBeamWeaponEffect and attach its particle emitter to the mouth dummy; mark the beam active
// Leaf: ?StartBeamEffect@CModeDragonFireBeam@NCreatureMode@@AAEXXZ
// Naming (PLAN5 agent A, P4A_C7I): PDB spelling ?StartBeamEffect@CModeDragonFireBeam@NCreatureMode@@AAEXXZ (Ego_r.pdb + FableWin.pdb;
//   placed by Ego_r object order and the FableWin caller match of 0x008E0780 FrameUpdate): the class moves into NCreatureMode (as
//   0x008E0780's FableWin name has it) and the member is private. Was ?StartBeamEffect@CModeDragonFireBeam@@QAEXXZ.
// Retail 0x008DB620, 481 bytes, plain `ret`.
// Shape: the visible shared bodies of GetSubDef (0x00669580) and GetEffectFromString (0x00669D30) keep the sub-def
//   and the effect type from escaping (one packed slot for effectType / the CIntelligentPointer temp / the key / the second
//   name, and the sub-def release keeps the pointer in ecx); operator= reads the item into a named local before SetPItem.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CTCGraphicAppearance::GetDummyObject
//   0x004C08C0, CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580, CSpecialEffectsDef::GetEffectFromString
//   0x00669D30, CTCDParticleEmitter::Create 0x006E0880 (static, __fastcall), CBaseIntelligentPointer
//   ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10 (CIntelligentPointer vtable
//   0x01238C6C), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020, CTCDParticleEmitter::AttachToThing
//   0x006E0BE0.
// Strings: "DRAGON_MOUTH_DUMMY" 0x01285B4C, "BEAM_ATTACK" 0x0127203C.
// Layout: CModeDragonFireBeam (PDB): owner creature +0x04, PBeamWeaponEffect +0x84, BeamActive +0x90; CThing graphic
//   appearance +0x64, def +0x70 (counted: count +4, slot 1 Destroy), interface bitset +0x20, map +0x44, flags +0x91.
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its shared body visible and out of line (pick-any).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CMODEDRAGONFIREBEAM_STARTBEAMEFFECT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/NCreatureMode_CModeDragonFireBeam.h"

void NCreatureMode::CModeDragonFireBeam::StartBeamEffect()
{
    if (BeamActive)
        return;
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    C3DVector position;
    CRightHandedSet axes;
    ParentThing.GetTCGraphicAppearance()->GetDummyObject("DRAGON_MOUTH_DUMMY", 0, 0, position, axes, 1.0f);
    if (ParentThing.GetPBaseDef()->GetSubDef(&effects) && effects->GetEffectFromString("BEAM_ATTACK", effect)) {
        PBeamWeaponEffect = CTCDParticleEmitter::Create(effect, position, false);
        CTCDParticleEmitter* emitter;
        if (IS_THING_ALIVE(PBeamWeaponEffect) && PBeamWeaponEffect->GetTC(&emitter))
            emitter->AttachToThing(ParentThing, 0x2a, "DRAGON_MOUTH_DUMMY", 0, 0.0f);
        BeamActive = true;
    }
}
