// CTCStealth::IsDangerThing(const CThing& thing) const -- true when the thing is in the component's danger list
// Leaf: ?IsDangerThing@CTCStealth@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00747450, 40 bytes, `ret 4`. Callee: the const __find_if 0x00748690. Caller: CombatDialogueManager::IsSpeechAllowed 0x008AF5F0.
// Name: Ego_r.pdb and FableWin.pdb ?IsDangerThing@CTCStealth@@QBE_NABVCThing@@@Z (tc_stealth.obj). Second proof of the class: the caller reaches this component through interface
//   54 = TCI_STEALTH, and +0x38 / +0x3C is the DangerThings vector SetAsInDanger 0x00747B80 fills. The catalog label CTCBuyableHouse::MovedInNotification is wrong: that function takes a long and is 0x006BF860.
// Shape: the found iterator is a named const_iterator; end() is read again after the call. Comparing the find result directly gives 37 bytes.
// TU: one retail compiland (tc_stealth.obj in Ego_r.pdb and FableWin.pdb). The unit is the landed row 0x00747B80, included below with no code of its own here (Option S).
#include "../src/compiled/00/74/CTCStealth_SetAsInDanger_00747b80.cpp"
