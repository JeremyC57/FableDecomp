// CAttackHistoryCombo::IsComboSuccess(const list<EDamageAttribute>& history) const -- match the combo pattern against the end of the attack history, newest first: each step requires a specific attribute, the same attribute as the previous attack, or a different one
// Leaf: ?IsComboSuccess@CAttackHistoryCombo@@QBE_NABV?$list@U?$pair@W4EDamageAttribute@@J@std@@V?$allocator@U?$pair@W4EDamageAttribute@@J@std@@@2@@std@@@Z
// Grade: MATCH (retry wave 2 sec2b): the history advances as attack = *attackIt++ (reverse_iterator post-increment returns the copy that is dereferenced)
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D7080, 146 bytes (+14 int3), __fastcall, ret 4, returns bool.
// No callees. Ego_r.pdb CAttackHistoryCombo: AttackCombo, a vector of {EAttackHistoryType, EDamageAttribute}
// pairs (retail 12-byte vector at +0), Multiplier +0x0C. The history is a list whose first word is the
// head node (node: next, prev, value +8).
// Shape: an empty history fails, an empty combo succeeds; the history is walked backwards from the last
// node with the current attack in edx, the combo backwards through a reverse iterator (`[ebx-8]` type,
// `[ebx-4]` attribute). A walked-off history (or a -1 attribute) turns the current attack into -1, which
// fails the next step. The history's begin node is a local homed in the dead argument slot. The
// history is walked with a reverse iterator (base kept in edi, compared against rend() == begin()).
// Option S thin row: the body is in the unit owner 0x006D7120.
#include "../src/compiled/00/6d/CTCHeroExperience_GetAttackVariationMultiplier_006d7120.cpp"
