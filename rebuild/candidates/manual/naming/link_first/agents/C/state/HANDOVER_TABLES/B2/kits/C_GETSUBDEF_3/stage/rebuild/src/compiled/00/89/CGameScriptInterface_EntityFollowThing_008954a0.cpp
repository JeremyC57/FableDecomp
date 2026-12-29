// CGameScriptInterface::EntityFollowThing(const CScriptThing& follower, const CScriptThing& target, float distance, bool keepUp) const -- when both script things are alive, let the follower follow the hero and post an EXPRESSION_FOLLOW "expression performed to" event from the target to the follower's entity-event component
// Leaf: ?EntityFollowThing@CGameScriptInterface@@UBEXABVCScriptThing@@0M_N@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008954A0, length 274 bytes (+ int3 padding), `ret 10h`.
// Signature from Ego_r.pdb: ?EntityFollowThing@CGameScriptInterface@@UBEXABVCScriptThing@@0M_N@Z.
// Callees: CScriptThing slots 75 IsAlive and 11 GetPThing (engine/CScriptThing.h), CGameDefinitionManager::Get @ 0x0044C6B0 (__fastcall),
//   CDefinitionManager::GetDef<CExpressionDef>(const CCharString&, CDefPointer<const CExpressionDef>*) const @ 0x00593666, CCharString(const char*,
//   long) @ 0x0099EBF0 ("EXPRESSION_FOLLOW" @ 0x012757EC) / ~CCharString @ 0x0099EAE0, the TC map lower bound @ 0x0040F020,
//   this interface's slot 235 EntitySetAsAllowedToFollowHero (cgsi_slots_aligned.tsv), operator new @ 0x00BFEA1A (0x20),
//   __ftol2 @ 0x00BFEA70, NEntityEvents::CEventExpressionPerformedTo(CThingCreatureBase*, long, const CDefPointer&, long,
//   long) @ 0x0084B010 (landed), CTCEntityEvents::AddEvent @ 0x008113C0, the def's slot 1 on release.
// Layout: retail CThing interface bitset +0x20 (TC 0x42 = +0x28 bit 2), map +0x44.
// Shape: the target thing is parked in the `push ecx` frame word, the follower thing kept in esi; the def pointer and
//   the expression name live in the dead `follower`/`target` argument slots (the name in its own block); the component
//   lookup is CThing::GetTC<CTCEntityEvents>, in line (FableWin.exe 0x02A6A35A calls it, and has the cast of the target at 0x02A6A18C); the def is released through the pointee's Release (`dec [ecx+4]`).
//   The release tests ecx straight from the slot (no eax staging) only when NEITHER callee that receives the def
//   slot's address escapes it: both bodies are in sight (the shared CDefinitionManager::GetDef<CExpressionDef> and the
//   event's constructor, engine/CDefinitionManager.h and engine/NEntityEvents_CEventExpressionPerformedTo.h) -- either alone leaves 17 lines.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_CTOR_BODY
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "fable_string.h"
#include "engine/CBaseObject.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#include "engine/CTCEntityEvents.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::EntityFollowThing(const CScriptThing& follower, const CScriptThing& target, float distance,
                                             bool keepUp) const
{
    if (!follower.IsAlive())
        return;
    if (!target.IsAlive())
        return;
    CThingCreatureBase* targetCreature = static_cast<CThingCreatureBase*>(target.GetPThing());
    CThing* followerThing = follower.GetPThing();
    CDefPointer<const CExpressionDef> def;
    {
        CCharString name("EXPRESSION_FOLLOW", -1);
        CGameDefinitionManager::Get().GetDef(name, &def);
    }
    CTCEntityEvents* events;
    if (followerThing->GetTC(&events)) {
        EntitySetAsAllowedToFollowHero(follower, true);
        events->AddEvent(new NEntityEvents::CEventExpressionPerformedTo(targetCreature, 0, def,
                                                                        (long)distance, keepUp));
    }
}
