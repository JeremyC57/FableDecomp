// CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd() -- while its hero is still alive: leave the crowd states, clear every opinion source the crowd pushed on the hero, and drop the hero's boast (interface 0x73); then the hero pointer and the creature-group base go
// Leaf: ??1CTCCreatureGroupBoastingCrowd@@UAE@XZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00784BD0, 196 bytes (plain `ret`). Vtable 0x0126B5DC.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CTCCreatureGroupBoastingCrowd::EnterCrowdState(long) @ 0x00784260,
// CTCBase::GetWorld() @ 0x00686A70, COpinionReactionManager::ClearOpinionSource(CThing*, bool) @ 0x007008C0, CVectorMap<
// ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, CTCBoastingCrowdControl::OnKillCrowd @ 0x00783240, ~CBaseIntelligentPointer @ 0x00A01C10, ~CTCCreatureGroup
// @ 0x004E5C71 (out of line: destroys the member map, then ~CTCBase; manifest label "_Dest_val<...>" is propagated).
// Layout: engine/CTCCreatureGroupBoastingCrowd.h; Ego_r.pdb has PHero +0x28, HeroOpinionSourcesPushed +0x40; the
// retail CTCCreatureGroup base is 0x24 bytes (its STLport map is 12 bytes), so PHero sits at +0x24 and the pushed-source count
// at +0x3c. CWorld's opinion reaction manager +0x74; CThing bitset +0x20 (0x73 = bit 19 of the +0x2c word), dead bit +0x91.
// Shape: a user destructor (own vtable store first); the manager is read into a named local before ClearOpinionSource's pushes;
// the count loop is `while (count > 0) { ...; --count; }` (rotated, the decrement stored then tested); the boast component is
// a named local loaded before its argument's GetPItem; the hero pointer member has no destructor of its own.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
class CTCBase;
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CTCBoastingCrowdControl.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/COpinionReactionManager.h"
#include "engine/CWorld.h"

CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd()
{
    if (PHero.Get() && !PHero.Get()->IsDead()) {
        EnterCrowdState(EBCS_OFFLINE);
        while (HeroOpinionSourcesPushed > 0) {
            COpinionReactionManager& manager = GetWorld().GetOpinionReactionManager();
            manager.ClearOpinionSource(*PHero.Get(), true);
            --HeroOpinionSourcesPushed;
        }
        CThing* hero = PHero.Get();
        if (hero->HasTC(TCI_BOASTING_CROWD_CONTROL)) {
            CTCBoastingCrowdControl* boast = static_cast<CTCBoastingCrowdControl*>(&hero->GetTC(TCI_BOASTING_CROWD_CONTROL));
            boast->OnKillCrowd(*PHero.Get());
        }
    }
}
