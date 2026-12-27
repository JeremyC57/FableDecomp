// CAIStateGroup_NymphFloatAround::Update() -- reset the nymph's attack flags and target, start flying around (or, back from limbo, play the teleport action first), poll CheckIfCanAttack every frame until ready, then stop flying and, if a target lies more than 1 unit away in the plane, face it; always Terminate()
// Leaf: ?Update@CAIStateGroup_NymphFloatAround@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: g_InvSqrtMantissaTable is GFastOneOverSqrtTable (?GFastOneOverSqrtTable@@3PAKA); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091C3D0, length 624 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (GetInterface 0xF5 = CTCNymph, bit 21 of +0x3c, unchecked), CBaseIntelligentPointer
// ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, CCreatureAction_NymphTeleportIntoLimbo
// ctor @ 0x008CA800 / ~CCombatActionBase @ 0x0062E900, AIAction_PerformActionAndWait @ 0x0097DB70, CTCNymph::StartFlyingAround
// @ 0x0080F5E0 / CheckIfCanAttack @ 0x0080F210 / StopFlyingAround @ 0x0080F870, GetPWorld @ 0x008FCFC0, CWorld::GetWorldFrame
// @ 0x0049D870, IsStopping @ 0x008FD010, the brain's virtual slot 2 (yield), CThing::GetPos @ 0x004C73D0, the physics
// body's virtual slot 74 (+0x128, set orientation), Terminate @ 0x008FCF40.
// Data: the reciprocal-square-root mantissa table @ 0x013CE558; 1.0f / 3.0f / 0.5f / 0.0f @ 0x0122DED8 / 0x0122DED4 /
// 0x0122F59C / 0x0122DEDC.
// Layout: local models. CTCNymph from Ego_r.pdb with the 12-byte retail spline vector (every member after FlightSpline is 4 lower):
// FlyingAround +0x40, CanAttack +0x58, ReadyToAttack +0x59, HasBeenInLimbo +0x5b, PTarget +0x68. Retail CThing physics body +0x60.
// Shape: the shared `push 0` serves both the StartFlyingAround argument and the action's wait flag; a planar direction with Z = 0
// normalised by the landed 0x007A6E20 inline Normalise, then a CRightHandedSet (Up 0,0,1; Forward) by reference.
// Naming (NF459, r454b unit with 0x008CA800): the CCreatureAction_NymphTeleportIntoLimbo constructor takes `CThingCreatureBase&` (PDB spelling ??0CCreatureAction_NymphTeleportIntoLimbo@@QAE@AAVCThingCreatureBase@@@Z); the construction passes `*p` for `p`, the same pointer, so the object is unchanged but for the callee name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_LOCALS_XYZ
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCNYMPH_FLOATAROUND
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32      // the deleting destructor 0x004D6915 is compiled for size
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_NymphTeleportIntoLimbo.h"
#include "engine/CTCNymph.h"
#include "engine/CWorld.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CAIStateGroup_NymphFloatAround.h"

inline void CTCNymph::ClearReadyToAttackFlags()       // ?ClearReadyToAttackFlags@CTCNymph@@QAEXXZ (FableWin.pdb, Ego_d.pdb), 0x0091C080, expanded here
{
    CanAttack = false;
    ReadyToAttack = false;
    PTarget = CIntelligentPointer<CThingCreatureBase>(0);
}
void CAIStateGroup_NymphFloatAround::Update()
{
    CTCNymph* nymph;
    GetCreature().GetTC(TCI_NYMPH, &nymph);
    nymph->ClearReadyToAttackFlags();
    if (!nymph->IsFlyingAround()) {
        if (nymph->GetHasBeenInLimbo()) {
            if (AIAction_PerformActionAndWait(CCreatureAction_NymphTeleportIntoLimbo(GetCreature()), false) != AI_ACTION_FINISHED) {
                Terminate();
                return;
            }
        } else
            nymph->StartFlyingAround(0);
    }
    long frame = GetWorld().GetFrame();
    while (!nymph->IsReadyToAttack()) {
        nymph->CheckIfCanAttack(frame);
        if (IsStopping() || !nymph->IsFlyingAround()) {
            Terminate();
            return;
        }
        PBrain->SuspendSuspendableProcess();
    }
    nymph->StopFlyingAround(-1);
    if (nymph->GetTarget()) {
        const CThing* creature = &GetCreature();
        const CThing* target = nymph->GetTarget();
        C3DVector direction = target->GetPos() - creature->GetPos();
        if (direction.GetSquaredMagnitude2D() > 1.0f) {
            direction.Z = 0.0f;
            direction.Normalise();
            GetCreature().GetPhysicsTC()->SetFacingAnglesFromRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), direction));
        }
    }
    Terminate();
}
