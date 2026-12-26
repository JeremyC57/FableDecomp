//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Literal (NF413, 2026-11-25): HEAD passed an extern data symbol that reloc_bindings.tsv bound to 0x0122D70E, retail's one pooled ""
//   (00 at 0x0122D70E, NUL-preceded); it is now that literal.
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008902e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GiveHeroObject@CGameScriptInterface@@UBEXABVCCharString@@J_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_CREATEANDADD
#define FABLE_RETAIL_PLAYER
#include "stlport/fable_containers.h"
#include "engine/fable_nscript_forward.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27   // GetPActiveProcess() reads PActiveProcess 0x013D2838
#include "engine/CSuspendableProcessMicrothread.h"

void CGameScriptInterface::GiveHeroObject(const CCharString& name, long slot, bool silent) const
{
    long index = DefinitionManager->GetDefGlobalIndexFromName(name);
    if (index <= 0)
        return;
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    hero->CreateAndAddObjectToInventory(index, slot, silent, "");
    if (!silent && CASuspendableProcess::GetPActiveProcess()) {
        const_cast<CGameScriptInterface*>(this)->NewScriptFrame();
        const_cast<CGameScriptInterface*>(this)->NewScriptFrame();
    }
}
