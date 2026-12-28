// CTCVillage::SetGuardWarningHero(CThingAICreature*) -- the hero that a guard of the village warns; 0: none
// Leaf: ?SetGuardWarningHero@CTCVillage@@QAEXPAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00933280, length 74 bytes. Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. It is written in the class (FableWin.pdb: tc_village.hpp, line 246;
//   engine/CTCVillage.h), and only ai_state_group_minion_guard_react_to_criminal.cpp calls it, from 0x00932CB1 (Update, 0x00932B50) and 0x0093323D (OnReplace, 0x009331E0).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, ~CBaseIntelligentPointer 0x00A01C10. The class table of the temporary is
//   0x0123E7E0, CIntelligentPointer<CThingAICreature>; the member is GuardWarningHero, +0xDC.
// The compiler writes this function in the file of OnReplace, which is included here and adds nothing of its own to this row.
#include "../src/compiled/00/93/CAIStateGroupMinionGuardReactToCriminal_OnReplace_009331e0.cpp"
