// Leaf: ?GetHighlightedItemText@CCategory@NInventory@@QBE?AVCWideString@@ABVCGameDefinitionManager@@@Z
// Flags: /Os
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_ITEM_DESCRIPTION_PASS33
#define FABLE_RETAIL_HIGHLIGHTED_ITEM_PASS33
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#include "fable_string.h"
class CGameDefinitionManager;
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/NInventory_CTCInventoryBase.h"

CWideString NInventory::CCategory::GetHighlightedItemText(const CGameDefinitionManager&) const
{
    CWideString text = ItemsInCategory[HighlightedItemIndex].GetItemDescription();
    if (text == L"") {
        const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
        long index = bank.FindIndexBySymbolCRC(CCharString("TXT_OBJT_EMPTY").GetCRC());
        if (index > 0)
            return PInventory->GetInventoryText(index);
    }
    return text;
}
