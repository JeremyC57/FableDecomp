// NCreatureMode::CModeSummonerDie::FrameUpdate() -- vtable slot 3: count the dying frames down; when they run out, a player-state creature is given the summoner-dead action
// Leaf: ?FrameUpdate@CModeSummonerDie@NCreatureMode@@UAEXXZ
// Naming (NF457, r454b unit with 0x008E4B80): the in-class CCreatureAction_SummonerDead constructor takes `CThingCreatureBase&`, ??0CCreatureAction_SummonerDead@@QAE@AAVCThingCreatureBase@@@Z as FableWin.pdb spells it (the out-of-line row 0x008E4B80); it stays inline here (retail expands it), so the object is unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008DFEF0, 94 bytes (+2 int3 padding).
// Name: slot 3 of the vtable 0x012682EC (rtti-vtables.tsv); slot 3 is CModeBase::FrameUpdate (the landed
// 0x0073AC50 is the base body CModeUnderground's slot 3 calls first), slot 5 the landed OnActivate 0x008D6920 that
// arms the counter at +0x74.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030 (action code
// 250, then the derived CCreatureAction_SummonerDead vtable 0x01287174 from its inline constructor),
// CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// Layout: CModeBase {vptr, creature +4}; m_framesToDie +0x74 (as the landed OnActivate); the creature's state byte +0x10
// (1 = the player creature, as OnActivate). Frame: the 8-byte CSoundPair() temporary, then the 0x114-byte action.
// Shape: `if (--count <= 0)` (decrement, compare, store); the zero register of the compare is reused for the
// CSoundPair zero stores, which land after the three argument pushes; the action is an unnamed temporary passed
// by reference and destroyed by the base destructor. Plain `ret`.
// Class (account C, 2026-12-25): the shared headers in place of the local copies of the action classes; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_SummonerDead.h"

namespace NCreatureMode {

struct CModeBase {                         // CTCCreatureModeManager::CModeBase
    virtual ~CModeBase();
    CThingCreatureBase* m_pThing;          // +0x04
};

struct CModeSummonerDie : CModeBase {
    unsigned char _pad08[0x74 - 0x08];     // CModeStandBase state
    long          m_framesToDie;           // +0x74
    virtual void FrameUpdate();
};

void CModeSummonerDie::FrameUpdate()
{
    if (--m_framesToDie <= 0) {
        CThingCreatureBase* creature = m_pThing;
        if (creature->GetType() == 1)
            creature->SetCurrentAction(CCreatureAction_SummonerDead(*creature));
    }
}

} // namespace NCreatureMode
