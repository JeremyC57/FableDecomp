// Leaf: ?GetQuestCards@CTCHeroCentre@@QBE_NAAV?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@Z
// CTCHeroCentre::GetQuestCards(vector<CIntelligentPointer<CThing>>& cards) const -- copy the quest-card pointers into `cards` (cleared first); false when there are none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077DBC0, length 116 bytes (+12 int3 padding), `ret 4`.
// Ego_r.pdb: ?GetQuestCards@CTCHeroCentre@@QBE_NAAV?$vector@V?$CIntelligentPointer@VCThing@@@@...@std@@@Z
// Callees: the out-of-line STLport vector<CIntelligentPointer<CThing>>::erase(first, last) @ 0x004AC0F0 (manifest
// "std::vector::clear"; called as cards.erase(cards.begin(), cards.end())), vector::resize(unsigned) @ 0x00739B40 (manifest
// label names the CParticleEmitter instantiation; same code), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / SetPItem
// @ 0x00A01B90 (the inline CIntelligentPointer operator=).
// Shape: `if (!empty()) { ...; return true; } return false;` (the false exit sits after the body); empty test on the loaded begin/end, resize to size(), then an index loop with STLport `*(begin() + i)` element access
// (size re-read each pass); the destination begin is read before the source element's GetPItem.
// Layout: retail QuestCards +0x18 (12-byte vector; engine/CTCHeroCentre.h has the 16-byte PDB layout).
// NF556 (2026-11-30): onto engine/CTCHeroCentre.h (FABLE_RETAIL_CTCHEROCENTRE_CLASS: the const member, QuestCards +0x18, sizeof 0x34 asserted)
//   with the shared STLport vector<CIntelligentPointer<CThing> > (resize 0x00739B40 / erase 0x004AC0F0 out of line, their landed PDB selves):
//   self Ego_r + FableWin ?GetQuestCards@CTCHeroCentre@@QBE_NAAV?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@Z.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CTCHEROCENTRE_CLASS
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCHeroCentre.h"

bool CTCHeroCentre::GetQuestCards(std::vector<CIntelligentPointer<CThing> >& cards) const
{
    cards.clear();
    if (!QuestCards.empty()) {
        cards.resize(QuestCards.size());
        for (unsigned int i = 0; i < QuestCards.size(); ++i)
            cards[i] = QuestCards[i];
        return true;
    }
    return false;
}
