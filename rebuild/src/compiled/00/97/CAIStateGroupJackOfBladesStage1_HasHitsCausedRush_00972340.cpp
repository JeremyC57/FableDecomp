// CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush() -- true when the boss's hit counter has reached the will-power indicator def's rush threshold (a zero threshold never rushes)
// Leaf: ?HasHitsCausedRush@CAIStateGroup_JackOfBladesStage1@@IAE_NXZ
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00972340, length 142 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined interface lookup, type 0xad = CTCBoss, `test ah,20h` on the
// presence dword at +0x34), CDefClassBase::GetSubDef<CAICreatureWillPowerIndicatorDef> @ 0x008C33E0 (on the
// creature's def at +0x70), the sub-def's virtual slot 1 (destroy) on the last release.
//
// Shape: the creature is a named local (edi); the out-parameter GetInterface template with its result
// ignored (miss arm reads the never-written boss local from the key slot); the sub-def pointer is a
// zero-initialised local in the same frame slot, filled by GetSubDef(&def), and released BY HAND on the
// pointer local (`if (--def->m_refCount == 0) def->Destroy();`, no null test) on both exits: the zero
// threshold exit returns false, the other keeps `boss->m_hitCount == def->HitsToRush` in bl across the
// release (`cmp [esi+10h],eax ; sete bl`). Member names of the boss/def fields are descriptive.
// Tried: release on the address-taken local (re-read from the frame each use, 166), this pointer copy (168; the
// lane spills into the wave-18 `mov esi,[eax+4] ; add eax,4 ; dec esi` release), a Release() member + hits local (168).
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x008C33E0 is called under the home row's own name.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#define FABLE_RETAIL_JACK_STAGE1_HASHITSCAUSEDRUSH
#define FABLE_RETAIL_CTCBOSS_GENERICCOUNTER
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
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CJackOfBladesBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroup_JackOfBladesStage1.h"

bool CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush()
{
    CTCBoss* boss;
    GetCreature().GetTC(&boss);
    CDefPointer<const CJackOfBladesBattleDef> def;
    GetCreature().PeekBaseDef().GetSubDef(&def);
    if (def->NumGetHitsBeforeRush == 0)
        return false;
    return boss->GetGenericCounter() == def->NumGetHitsBeforeRush;
}
