// Leaf: ?GetActiveExclusiveQuestName@CQuestManager@@QBEABVCCharString@@XZ
// CQuestManager::GetActiveExclusiveQuestName  @0x004b0540
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// module: CQuestManager  __fastcall  returns CCharString*
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEEXCLUSIVEQUESTNAME_ONE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_ISEXCLUSIVE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CQuestManager.h"
#include "engine/CTCQuestCard.h"

const CCharString& CQuestManager::GetActiveExclusiveQuestName() const
{
    for (std::list<CIntelligentPointer<CThing> >::const_iterator it = ActiveQuestCards.begin(); it != ActiveQuestCards.end(); ++it) {
        const CThing* thing = (*it).Get();
        if (thing) {
            const CTCQuestCard* card;
            thing->PeekTC(TCI_QUEST_CARD, &card);
            if (card && card->IsExclusive())
                return card->ScriptQuestName;
        }
    }
    return CCharString::NullString;
}
