// NPlayerGui::CDrawQuestInfo::AddMiniGameBar(EMiniGameType type, CThing* thing) -- create a mini-game bar element (green colour), append it,
// pick its graphic from the player GUI def by type (types 3..5 also get a red fade colour); type 6 takes the graphic of the
// living thing's inventory item (TC 0x1a) and adds a counter element whose ID goes into the bar's ExtraElements; returns the bar's ID.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064FC23, length 401 bytes, `ret 8`.
// Callees: operator new 0x00BFEA1A (0x40, 0x2c); CQuestInfoElementMiniGameBar(EMiniGameType) 0x00656CAA; CCountedPointer ctor 0x00656F2F,
// converting copy 0x00654C8F, dtor 0x00654C63; CDrawQuestInfo::AddElement 0x0064A3ED; PeekGuiDef 0x00438570 (__fastcall);
// IS_THING_ALIVE<CThing*> 0x0040DCE0; std::bitset::test 0x00410DE0; CVectorMap LowerBound const 0x004365B0; CTCInventoryItem
// GetEngineGraphic 0x005D92D0; CQuestInfoElementCounter(long, long, float) 0x00656BD8; CCountedPointer<Counter> ctor 0x006570FA,
// converting copy 0x00654BC0, dtor 0x00654B94; vector<long>::push_back 0x00485FF3.
// Layout: CQuestInfoElementMiniGameBar (Ego_r.pdb -4): Type +0x1c, Percentage +0x20, Colour +0x24, FadeColour +0x28, Updatable +0x2c,
// Graphic +0x30, ExtraElements +0x34. CPlayerGuiDef graphics +0x468/+0x474..+0x484 (descriptive names).
// Shape: frame-pointer size TU; the bar pointer read once into esi after AddElement (named local); case 6 tests the TC bit
// with a pushed literal and the GetTC lookup. IS_THING_ALIVE has a same-TU read-only stand-in body, so the conversion
// temporary's slot (the dead `type` argument) does not escape and VC7.1 reuses it for the lookup key, as retail.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets). Spellings unified: 00654c8f: ??$?0UCQuestInfoElementMiniGameBar@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABU?$CCountedPointer@UCQuestInfoElementMiniGameBar@NPlayerGui@@@1@@Z -> ??$?0UCQuestInfoElementMiniGameBar@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABV?$CCountedPointer@UCQuestInfoElementMiniGameBar@NPlayerGui@@@1@@Z; 0064a3ed: ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXU?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z -> ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXV?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z; 00654bc0: ??$?0UCQuestInfoElementCounter@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABU?$CCountedPointer@UCQuestInfoElementCounter@NPlayerGui@@@1@@Z -> ??$?0UCQuestInfoElementCounter@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABV?$CCountedPointer@UCQuestInfoElementCounter@NPlayerGui@@@1@@Z
// Naming wave 18: the interface-presence stand-in CTCBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU read-only stand-in for the IS_THING_ALIVE<CThing*> instantiation (out of line in retail): the argument's
//   address does not escape, so VC7.1 can reuse its slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064fc23 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
