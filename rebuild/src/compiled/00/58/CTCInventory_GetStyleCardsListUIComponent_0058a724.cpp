// CTCInventory::ConstructStyleCardsScreen(long, long, long, NUISystem::CComponent*) -- passes its arguments on to GetStyleCardsListUIComponent (0x005850FD)
// Leaf: ?ConstructStyleCardsScreen@CTCInventory@@QAEXJJJPAVCComponent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0058A724.
// Name: Ego_r.pdb 0x005FE702 (5 bytes) + FableWin.pdb 0x02124B73. The landed caller 0x0041E6D3 binds it.
// Size mode: 0x0058A724 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"

void CTCInventory::ConstructStyleCardsScreen(long tot_num_haircut_cards, long tot_num_facial_hair_cards, long tot_num_tattoo_cards,
                                             NUISystem::CComponent* pparent_list)
{
    GetStyleCardsListUIComponent(tot_num_haircut_cards, tot_num_facial_hair_cards, tot_num_tattoo_cards, pparent_list);
}
