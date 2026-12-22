// NCreatureMode::CModeScorpionKingExhausted::OnActivate() -- the scorpion king tires: stand-mode activation, clear the type-9 component's active flag, recovery countdown = the battle def's exhaustion time in frames, re-apply the weapon filter, switch its physics to mode 8, clear thing flag bit 0 at +0xbc and, when no action is running, reset the creature's current action
// Leaf: ?OnActivate@CModeScorpionKingExhausted@NCreatureMode@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DA2E0, 195 bytes (`ret`).
// Callees: CModeStandBase::OnActivate 0x008621A0 and CTCCreatureModeManager::CModeBase::OnActivate 0x0073AAC0 (both qualified);
// CDefClassBase::GetSubDef(CDefPointer<const CScorpionKingBattleDef>*) 0x008C5A50 (manifest "GetSubDef<CAICreatureWillPowerIndicatorDef>"
// is a byte-twin label); CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inlined HasTC/GetTC, type 9 = bit 9 of +0x20);
// __ftol2 0x00BFEA70; the physics object's (+0x60) virtual slot 43 (+0xac); CThingCreatureBase::IsPerformingAnyAction 0x006622A0;
// PCreature's virtual slot 28 (+0x70); the def's virtual slot 1 (delete at zero references).
// Globals: the frames-per-second long 0x01375550.
// Layout (PDB CModeScorpionKingExhausted 0x80, matches retail): CModeStandBase 0x68, RecoveryCount +0x68, Filter +0x6c,
// PCreature +0x78, bRecovering +0x7c. Thing: def +0x70, physics +0x60, flags +0xbc. The battle def's float at +0x40 is the
// exhaustion time (its PDB name is not pinned down: the def's base sits below the PDB's).
// Shape: GetSubDef has a same-TU out-slot-only stand-in body, so the out word is reused by the LowerBound key; the thing's
// def class is read before the out CDefPointer is zeroed; the def is copied out of it into a holder (ebp) read once for the
// time and released at the end without a null test (`dec [ebp+4] ; jne`); the component is HasTC + a returned GetTC with
// the end/hit choice as one ternary (the landed 0x008D8F30 idiom; null when absent, written unconditionally); ParentThing
// is read into a local once for the flag clear and the IsPerformingAnyAction call.
// Naming (NF126, 2026-11-20): the local CModeBase stand-in replaced by the shared nested CTCCreatureModeManager::CModeBase
//   (engine/CTCCreatureModeManager.h, FABLE_RETAIL_CMODEBASE_VIRTUALS).
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x008C5A50 GetSubDef<CScorpionKingBattleDef> is called by its own name.
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTHINGPHYSICAL_HITSETTERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargeted.h"
#include "engine/CDefPointer.h"
#include "engine/CScorpionKingBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"

namespace NCreatureMode {
class CModeScorpionKingExhausted : public CModeStandBase {
public:
    virtual void OnActivate();
private:
    long                RecoveryCount;               // +0x68
    CAnimFilterOfGroup  Filter;                      // +0x6c
    CThingCreatureBase* PCreature;                   // +0x78
    bool                bRecovering;                 // +0x7c
};

void CModeScorpionKingExhausted::OnActivate()
{
    CModeStandBase::OnActivate();
    CDefPointer<const CScorpionKingBattleDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    float exhausted_time = def->UnderGroundTime;
    CTCTargeted* targeted = 0;
    GetParentThing().GetTC(TCI_TARGETED, &targeted);
    targeted->SetTargetable(false);
    RecoveryCount = (long)(exhausted_time * CMainGameComponent::GetConstantFPS());
    CModeBase::OnActivate();
    GetParentThing().GetPhysicsTC()->SetInteractionFlags(8);
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(GetParentThing());
    creature.SetAsDamageable(false);
    if (!creature.IsPerformingAnyAction())
        PCreature->SetAsDrawable(false);
}
}
