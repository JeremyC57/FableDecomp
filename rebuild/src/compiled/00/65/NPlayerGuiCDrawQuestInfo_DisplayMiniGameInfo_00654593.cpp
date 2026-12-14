//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawQuestInfo::DisplayMiniGameInfo(bool, long, long) -- remove the current mini-game bar (its extra elements first), then optionally add a new one and remember its index
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00654593, length 143 bytes.
//   Callees: CQuestInfoElement::GetType (slot 3, virtual), CDrawQuestInfo::RemoveElement(long) @ 0x00647357,
//   CDrawQuestInfo::AddMiniGameBar(EMiniGameType, long) @ 0x0064FC23.
//   Layout: PDB CDrawQuestInfo, retail 4 lower from GuiMode on: MiniGameElementIndex +0x3c, Elements +0x58.
//   CQuestInfoElementMiniGameBar: ExtraElements vector<long> at +0x34 (first) / +0x38 (last) in the shipped build.
//   Shape: frame-pointer size TU; the element walk re-reads the list head (calls in the loop) and does NOT stop at the match;
//   the extra-element loop counts an unsigned index kept in the frame (`and [ebp-4],0`, `jb`) and reads `*(begin() + i)`;
//   the index member is re-read for every use.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00654593 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DisplayMiniGameInfo@CDrawQuestInfo@NPlayerGui@@QAEX_NW4EMiniGameType@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_STLP_LIST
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

#pragma optimize("y", off)
#pragma optimize("s", on)
void NPlayerGui::CDrawQuestInfo::DisplayMiniGameInfo(bool show, EMiniGameType type, long data)
{
    if (MiniGameElementIndex > 0) {
        typedef std::list<CCountedPointer<CQuestInfoElement> > ElementList;
        for (ElementList::iterator it = Elements.begin(); it != Elements.end(); ++it) {
            CQuestInfoElement* element = it->Get();
            if (element->ID == MiniGameElementIndex && element->GetType() == QUEST_INFO_ELEMENT_MINIGAME_BAR) {
                CQuestInfoElementMiniGameBar* bar = static_cast<CQuestInfoElementMiniGameBar*>(element);
                for (unsigned i = 0; i < bar->ExtraElements.size(); ++i)
                    RemoveElement(bar->ExtraElements[i]);
            }
        }
        RemoveElement(MiniGameElementIndex);
        MiniGameElementIndex = 0;
    }
    if (show)
        MiniGameElementIndex = AddMiniGameBar(type, data);
}
