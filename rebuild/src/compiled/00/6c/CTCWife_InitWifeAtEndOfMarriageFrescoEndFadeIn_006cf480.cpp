// CTCWife::InitWifeAtEndOfMarriageFrescoEndFadeIn() -- once the wedding fresco has faded in, the wife's def sub-def (CWifeDef) is fetched from her thing's def and a positive Dowry is paid into the living hero's CTCHeroStats
// Leaf: ?InitWifeAtEndOfMarriageFrescoEndFadeIn@CTCWife@@QAEXXZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CF480, 163 bytes (+13 int3). __fastcall, `ret`.
// Callees: CDefClassBase::GetSubDef<CWifeDef>(CDefPointer<const CWifeDef>*) 0x006D3DC0 (manifest label names the
//          CAICreatureWillPowerIndicatorDef instantiation; propagated), CTCBase::GetPlayerManager() 0x00686D40,
//          CPlayerManager::GetMainPlayer() 0x00449970, CPlayer::GetPControlledCreature() 0x00487DC0, LowerBound 0x0040F020,
//          CTCHeroStats::AddMoney(long, bool) 0x0057B327, the sub-def's slot 1 on release.
// Shape: the owner's def pointer (CThing PDef +0x70) is read into a local and null-tested first; the sub-def pointer is
//        zeroed between that load and its test (`mov [esp+4],0`); GetSubDef is a same-TU noinline stand-in body that fills
//        it through `T**` (writes only the out slot), so it is read back into edi right after the call (before `test al,al`)
//        and kept there for the Dowry reads and the hand release; the Dowry test guards the hero lookup; interface 4
//        (CTCHeroStats, byte +0x20 bit 4) is fetched through the out-parameter GetInterface whose end/hit choice is one
//        ternary (the component lands straight in ecx) into the shared key word; AddMoney gets the re-read Dowry and true.
//        The early return on a null owner def skips the release because the sub-def is known null.
// Layout: CTCWife ParentThing +0x04; CThing PDef +0x70; CWifeDef Dowry +0x28 (PDB 40).
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x006D3DC0 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_ADDMONEY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWifeDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCWife.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"

void CTCWife::InitWifeAtEndOfMarriageFrescoEndFadeIn()
{
    CDefPointer<const CWifeDef> def;
    if (ParentThing->HasBaseDef()) {
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && def->Dowry > 0) {
            CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (hero && !hero->IsDead()) {
                CTCHeroStats* stats;
                if (hero->GetTC(&stats))
                    stats->AddMoney(def->Dowry, true);
            }
        }
    }
}
