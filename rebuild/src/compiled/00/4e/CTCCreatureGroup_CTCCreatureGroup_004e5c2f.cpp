// CTCCreatureGroup::CTCCreatureGroup(CThing* thing) -- CTCBase(thing), own vtable, MemberCount = ActiveMemberCount = 0, ShutdownOnEmpty = true, then the empty Members map
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E5C2F, 44 bytes. Manifest label "CScrollingViewport::CScrollingViewport"
// is propagated and rejected: the vtable stored is 0x0124326C = CTCCreatureGroup (rtti-vtables.tsv).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (landed), the Members map constructor @ 0x004E4082
// (out of line; manifest "CDisplayManager::CopyBackBufferToTexture" is a propagated name).
//
// Shape: a size-optimised TU (`#pragma optimize("s", on)`): the pass-through `push dword ptr [esp+8]`
// and the `and dword ptr [..],0` zero stores; the init-list scalars are scheduled around the vtable store
// and the map member's constructor is called last.
// Layout = Ego_r.pdb CTCCreatureGroup (PDB 40 bytes, retail 0x24: the map is 12 bytes): CTCBase 0xC,
// MemberCount +0xC, ActiveMemberCount +0x10, ShutdownOnEmpty +0x14, Members
// (map<unsigned __int64, CGroupMemberData>) +0x18.
// Leaf: ??0CTCCreatureGroup@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase_Calls (which bound ??0CTCBase_Calls@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureGroup@@QAE@AAVCThing@@@Z).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"
template <> std::map<unsigned __int64, CGroupMemberData>::map();                     // 0x004E4082, a call here
#pragma optimize("s", on)

CTCCreatureGroup::CTCCreatureGroup(CThing& thing)
    : CTCBase(thing)
    , MemberCount(0)
    , ActiveMemberCount(0)
    , ShutdownOnEmpty(true)
{
}
