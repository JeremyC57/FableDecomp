// CTCTavernGame::GivePrize() -- give the hero the tavern game's prize object and renown, tell every creature around the table owner that the hero won (opinion deed TAVERN_GAME_WIN), and mark the prize given
// Leaf: ?GivePrize@CTCTavernGame@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EB590, 631 bytes (+ int3 padding), plain `ret`. Ego_r.pdb / FableWin.pdb
//   ?GivePrize@CTCTavernGame@@QAEXXZ (public; engine/CTCTavernGame.h binds 0x005EB590; FrameUpdate's case 9 reads HasPrizeBeenGiven).
// Callees: CDefClassBase::GetSubDef<CTavernGameDef> 0x005ED4A0 (the inline GetDef; same-TU body), CPlayerManager::GetMainPlayer()
//   const 0x00449960 (on CMainGameComponent::PMainGameComponent 0x013B86A0's player manager word +0x1C), CPlayer::GetPControlledCreature
//   0x00487DC0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (GetTC<CTCHeroReceiveItems> 203 / <CTCHeroOpinionDeedLog>
//   81 / <CTCOwnedEntity> 51), CTCBase::PeekPlayerManager 0x00686D50, CPlayerManager::GetMainPlayerNumber 0x00449700, CThing::GetPos
//   0x004C73D0, CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, CThingObject::Create 0x00703210 (__fastcall),
//   CTCHeroReceiveItems::GiveItem 0x007CAB30, CTCTavernGame::GetHeroStats 0x005EB4B0, CTCHeroStats::AddRenown 0x0057D8BE, malloc
//   0x00BFEA0E (the creature list's header), CBaseIntelligentPointer::GetPItem 0x00A01B50 (CTCOwnedEntity::GetPOwner),
//   CTCPhysicsBase::GetBoundingInfo 0x006AF640, CTCBase::PeekThingSearchTools 0x00686D90, CThingSearchTools::GetAllThings
//   <CThingAICreature, list<CThingAICreature*>, CThingFilter_OverlappingCircle> 0x005ED7D0 (same-TU body), CTCHeroOpinionDeedLog::PostDeed
//   0x006C6990, ~_List_base<CThingAICreature*> 0x004AB4F0 (out of line); the def's release (slot 1). Data: "" 0x0122D70E.
// Lever (chunk 1011b, c2prio): the player manager is a named reference (`const CPlayerManager& player_manager = PeekPlayerManager();`).
//   The named call result adds one candidate to the prize block (K 8 -> 9), so `player` and `prize` (prio 36, keys 95 / 58) are
//   coloured before `hero` (36, key 5): both take esi, and the def pointer's piece, which overlaps the prize, takes edi -- retail's
//   `mov edi,[esp+10h] ; ... mov ecx,[edi+180h]` before the Create pushes (0x005EB677) and `mov esi,eax` for the prize (0x005EB69B).
//   Unnamed, `hero` (34) is coloured first and the def piece (46) takes esi, leaving edi to the prize.
// Shape: the owned-entity component pointer is not tested (an absent component reads the uninitialised word, as retail); the deed log
//   is tested only through HasTC; the prize's orientation is the set Up (0,0,1), Forward (0,1,0).
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, C32W form, 2026-12-11): the row defined GetSubDef<CTavernGameDef> as a strong
//   explicit specialization (COMDAT selection 1), so the includers that emit the shared header body as a pick-any COMDAT (landed
//   0x007D2FF0 CoinGolf FrameUpdate, Codex pass 32 row 0x007D00F0 ShoveHaPenny FrameUpdate, the owner 0x005ED4A0) gave LNK2005 in the
//   full-definer link. The same body now comes from engine/CDefClassBase_GetSubDef.h at the same point of the TU (still visible, still
//   out of line), and the object emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88). Was: a same-TU strong
//   `template <>` definition.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_ADDRENOWN
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_STLP_LIST
// NF246 (2026-11-22, the 0x004AB4F0 family, nf243 NOTES section 2): FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE (a noinline `~list() {}`,
//   so the leaf called ~list and bound it at 0x004AB4F0) -> FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE (NF241's swap): ~list
//   inline, the leaf calls ~_List_base<CThingAICreature*> 0x004AB4F0 out of line, as retail (the 5-byte ~list jmp is 0x004AC080).
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#include "stlport/fable_containers.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
// GetSubDef<CTavernGameDef> 0x005ED4A0 (landed, same body, now from the shared header; as the landed FrameUpdate 0x005EB9E0): retail's TU holds it, so VC7.1 sees
// the def slot is not captured and keeps the def in edi across the later calls.
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroReceiveItems.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_OverlappingCircle.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"

void CTCTavernGame::GivePrize()
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    CThing* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCHeroReceiveItems* receive_items;
    if (hero->GetTC(&receive_items) && receive_items) {
        const CPlayerManager& player_manager = PeekPlayerManager();
        long player = player_manager.GetMainPlayerNumber();
        C3DVector position = ParentThing->GetPos();
        CRightHandedSet orientation(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f));
        CThingObject* prize = CThingObject::Create(def->Prize, position, player, &orientation, 0, "");
        receive_items->GiveItem(*prize, false);
        {
            CTCHeroStats* hero_stats;
            GetHeroStats(&hero_stats);
            hero_stats->AddRenown(def->PrizeRenown);
        }
        CTCHeroOpinionDeedLog* deed_log;
        if (hero->GetTC(&deed_log)) {
            std::list<CThingAICreature*> creatures;
            CTCOwnedEntity* owned_entity;
            ParentThing->GetTC(&owned_entity);
            C3DVector centre;
            float radius;
            owned_entity->GetPOwner()->GetPhysicsTC()->GetBoundingInfo(centre, radius);
            PeekThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_OverlappingCircle(centre, radius), creatures);
            for (std::list<CThingAICreature*>::iterator it = creatures.begin(); it != creatures.end(); ++it)
                deed_log->PostDeed(OPINION_DEED_TYPE_TAVERN_GAME_WIN, hero->GetPos(), 0, *it, OPINION_POST_DEED_TYPE_RECIPIENT, false, false, 0,
                                   false, 0);
        }
    }
    HasPrizeBeenGiven = true;
}
