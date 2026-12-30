// CTCInventoryMap::DropQuest(long quest) -- notes the quest that is to be dropped
// Leaf: ?DropQuest@CTCInventoryMap@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA900: a store at +0x1A4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYMAP_DROPQUEST
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
void CTCInventoryMap::DropQuest(long quest)
{
    QuestToBeDropped = quest;
}
