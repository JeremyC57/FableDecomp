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
