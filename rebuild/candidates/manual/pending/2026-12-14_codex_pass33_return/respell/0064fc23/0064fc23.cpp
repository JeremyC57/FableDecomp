// Leaf: ?AddMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAEJW4EMiniGameType@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_ENGINEGRAPHIC
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_MINIGAME_OFFSET
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"

#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CTCInventoryItem.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
long NPlayerGui::CDrawQuestInfo::AddMiniGameBar(EMiniGameType type, long data)
{
    CCountedPointer<CQuestInfoElementMiniGameBar> element(new CQuestInfoElementMiniGameBar(type));
    AddElement(element);
    CQuestInfoElementMiniGameBar* bar = element.Get();
    bar->Colour = CRGBColour(0, 255, 0, 255);
    const CPlayerGuiDef& gui = CPlayerGui::PeekGuiDef();
    switch (type) {
    case MINIGAME_FISHING:
        bar->Graphic = gui.MiniGameFishingLeftGraphic;
        break;
    case MINIGAME_DIGGING:
        bar->Graphic = gui.MiniGameDiggingGraphic;
        break;
    case MINIGAME_PICKPOCKET:
        bar->Graphic = gui.MiniGamePickpocketGraphic;
        bar->FadeColour = CRGBColour(255, 0, 0, 255);
        break;
    case MINIGAME_PICKLOCK:
        bar->Graphic = gui.MiniGamePicklockGraphic;
        bar->FadeColour = CRGBColour(255, 0, 0, 255);
        break;
    case MINIGAME_STEAL:
        bar->Graphic = gui.MiniGameStealGraphic;
        bar->FadeColour = CRGBColour(255, 0, 0, 255);
        break;
    case MINIGAME_TROPHY: {
        // Both public records use long. FableWin passes this argument to
        // IS_THING_ALIVE<CThing*> and retail reads its component map.
        CThing* trophy = reinterpret_cast<CThing*>(data);
        const CTCInventoryItem* item;
        if (IS_THING_ALIVE(trophy) && trophy->PeekTC(TCI_INVENTORY_ITEM, &item))
            bar->Graphic = item->GetEngineGraphic().BankIndex;
        CCountedPointer<CQuestInfoElementCounter> count(
            new CQuestInfoElementCounter(gui.MiniGameTrophyGotGraphic, 0, 1.0f));
        AddElement(count);
        bar->ExtraElements.push_back(count->ID);
        break;
    }
    }
    return bar->ID;
}
