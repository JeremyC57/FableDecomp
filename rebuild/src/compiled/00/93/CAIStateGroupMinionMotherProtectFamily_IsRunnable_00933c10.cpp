// CAIStateGroup_MinionMotherProtectFamily::IsRunnable() -- runnable when the creature's family component (interface 8)
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// names a family member under threat that the mother can see; remember it in PFamilyMember.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00933C10, length 165 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x004365B0 (inlined GetInterface, type 8 = bit 8 of the bitset dword at +0x20),
// the component's virtual slot 29 (+0x74, returns the threatened family thing), CanCreatureSeeCreature @ 0x008645E0
// (__fastcall viewer, target, false), the converting CIntelligentPointer temporary (vtable 0x0125AAEC):
// CBaseIntelligentPointer ctor @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Shape: the GetInterface result is used straight as `this` in the virtual call (entry-returning lookup), then
// `PFamilyMember = thing` through the 8-byte temporary that reuses the key slot. No engine header for this class.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// Name fix (agentNF6 2026-11-10): NCreatureAI::IsAwareOfThing 0x008645E0 is ?IsAwareOfThing@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z (Ego_r.pdb / FableWin.pdb), was a free CanCreatureSeeCreature(const CThing*, const CThing*, bool).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
//   {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x004365B0.
//   entry-returning lookup (the caller tests HasTC first and uses the entry's component directly)
//   `PThing = thing` is the converting-temporary + inline `SetPItem(other.GetPItem())` assignment.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00933c10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsRunnable@CAIStateGroup_MinionMotherProtectFamily@@UAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_MINION_MOTHER_PROTECT_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_MinionMotherProtectFamily.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NCreatureAI.h"

bool CAIStateGroup_MinionMotherProtectFamily::IsRunnable()
{
    const CTCTargetingBase* targeting;
    if (GetCreature().PeekTC(&targeting)) {
        const CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
        if (enemy && NCreatureAI::IsAwareOfThing(&GetCreature(), enemy, false)) {
            PEnemy = enemy;
            return true;
        }
    }
    return false;
}
