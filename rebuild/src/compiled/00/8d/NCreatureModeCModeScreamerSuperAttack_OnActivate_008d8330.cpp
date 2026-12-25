// Leaf: ?OnActivate@CModeScreamerSuperAttack@NCreatureMode@@UAEXXZ
// NCreatureMode::CModeScreamerSuperAttack::OnActivate() -- the stand-mode activation, suspend the creature's animation when it is in state 1, then (while the target is alive) look up the "SUPER_ATTACK_BEAM" effect in the thing definition's special-effects sub-def, spawn it at the creature and keep it in PLightningBeamParticleEmitter
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D8330, 285 bytes, plain `ret` (virtual).
// Callees: CModeStandBase::OnActivate 0x008621A0 (qualified base call, first), CThingAICreature::SuspendAI(bool,
//   long) 0x00833A10, CBaseIntelligentPointer::GetPItem 0x00A01B50 (PTarget +0x74, twice), CDefClassBase::GetSubDef<
//   CSpecialEffectsDef>(CDefPointer<const CSpecialEffectsDef>&) 0x00669580, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CSpecialEffectsDef::GetEffectFromString(const CCharString&, long&) 0x00669D30 (result
//   ignored), CThing::GetPos 0x004C73D0, __fastcall CreateEffectThing(long, const C3DVector*, bool) 0x006E0880,
//   CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / dtor 0x00A01C10.
// Layout: Ego_r.pdb CModeScreamerSuperAttack (0x84): PTarget +0x74, PLightningBeamParticleEmitter +0x7C; CModeStandBase
//   ParentThing +0x04. Thing (retail offsets): state byte +0x10, PBaseDef +0x70, Dead bit 0 of +0x91.
// Shape: the def copy is add-ref'd around GetSubDef and released; the effect sub-def is released by hand at the end. The
// effect-type long is declared before the sub-def slot, and GetEffectFromString gets a same-TU stand-in body (writes only the
// `long&`), so VC7.1 knows the word does not escape and stores its zero first, after the def's null test, as retail.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeScreamerSuperAttack.h and the shared CThing, CIntelligentPointer in place of the local copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_READYFORMELEE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CTCCombat.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeScreamerSuperAttack.h"
#include "engine/ThingAlive.h"
void NCreatureMode::CModeScreamerSuperAttack::OnActivate()
{
    CModeStandBase::OnActivate();
    if (GetParentThing().GetType() == 1)
        static_cast<CThingAICreature&>(GetParentThing()).SuspendAI(true, this);
    if (!IS_THING_ALIVE(PTarget))
        return;
    long effect = 0;
    CDefPointer<const CSpecialEffectsDef> pdef;
    GetParentThing().GetPBaseDef()->GetSubDef(&pdef);
    pdef->GetEffectFromString("SUPER_ATTACK_BEAM", effect);
    CThing* beam = CTCDParticleEmitter::Create(effect, GetParentThing().GetPos(), false);
    if (IS_THING_ALIVE(beam))
        PLightningBeamParticleEmitter = CIntelligentPointer<CThing>(beam);
}
