// CTCInventoryQuests::GetQuestPositionAndRemoveIt(long quest_def_index) -- takes the live quest with this definition out of the displayed quests; its place, or -1
// Leaf: ?GetQuestPositionAndRemoveIt@CTCInventoryQuests@@QAEJJ@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0061A2C0, 153 bytes.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, std::__copy 0x004AA610, the virtual destructor of the last pointer.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_CTCINVENTORYQUESTS_GETQUESTPOSITIONANDREMOVEIT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryQuests.h"

long CTCInventoryQuests::GetQuestPositionAndRemoveIt(long quest_def_index)
{
    for (std::vector<CIntelligentPointer<CThing> >::iterator it = DisplayQuests.begin(); it != DisplayQuests.end(); ++it) {
        const CThing* quest = it->Get();
        if (quest && !quest->IsDead() && quest->GetDefGlobalIndex() == quest_def_index) {
            const long position = it - DisplayQuests.begin();
            DisplayQuests.erase(it);
            return position;
        }
    }
    return -1;
}
