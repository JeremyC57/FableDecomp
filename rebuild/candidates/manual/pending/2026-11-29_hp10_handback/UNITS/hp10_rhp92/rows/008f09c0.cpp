// Retail 0x008F09C0. Commits the highlighted index at +0x30C into the selected
// Leaf: ?SelectCard@CTCTavernGameCardBase@@UAE_NXZ
// index at +0x308 and unconditionally reports success.
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CQuestCardScreen` replaced by the shared header
//   engine/CTCTavernGameCardBase.h (declaration line 82, virtual, opt-in FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?SelectCard@CQuestCardScreen@@QAE_NXZ. Fields by offset: m_selectedIndex -> SelectedCard, m_highlightedIndex -> HighlightedCard.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCTavernGameCardBase.h"

bool CTCTavernGameCardBase::SelectCard()
{
    SelectedCard = HighlightedCard;
    return true;
}