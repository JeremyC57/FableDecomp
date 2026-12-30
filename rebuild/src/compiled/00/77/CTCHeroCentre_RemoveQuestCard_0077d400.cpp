// CTCHeroCentre::RemoveQuestCard(CThing* pThing) -- takes the live quest card out of the list
// Leaf: ?RemoveQuestCard@CTCHeroCentre@@QAEXPAVCThing@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0077D400, 104 bytes.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, std::__copy 0x004AA610, the virtual destructor of the last pointer.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCHEROCENTRE_CLASS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCHeroCentre.h"

void CTCHeroCentre::RemoveQuestCard(CThing* pThing)
{
    for (std::vector<CIntelligentPointer<CThing> >::iterator it = QuestCards.begin(); it != QuestCards.end(); ++it) {
        const CThing* card = it->Get();
        if (card && !card->IsDead() && pThing == card) {
            QuestCards.erase(it);
            return;
        }
    }
}
