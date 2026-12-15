// Leaf: ??0CCreatureAction_OnGenerate@@QAE@AAVCThingCreatureBase@@@Z
// CCreatureAction_OnGenerate::CCreatureAction_OnGenerate(CThingCreatureBase&) -- base CCombatActionBase(owner, 250, GetSoundPair(owner, CCharString(0)))
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DBB0, length 79 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (null text, -1), CCombatActionBase::GetSoundPair @ 0x008561A0,
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCharString::~CCharString @ 0x0099EAE0.
// Identity: Ego_r.pdb / FableWin.pdb ??0CCreatureAction_OnGenerate@@QAE@AAVCThingCreatureBase@@@Z (vtable 0x01268DEC, RTTI
//   .?AVCCreatureAction_OnGenerate@@), the constructor engine/CCreatureAction_OnGenerate.h defines in class (FABLE_RETAIL_CCREATUREACTION_ONGENERATE).
// TU (PLAN3 G02, from the tools02d retro screen): both PDBs list this constructor in tc_creature_generator.obj with
//   CTCCreatureGenerator::CreateCreatures 0x0074B2B0 (Ego_r 0x0075FED0 / 0x0075E740, FableWin 0x02518C20 / 0x02517A20): it is the
//   pick-any copy that unit emits from the header's inline constructor. This row is an Option S thin row of that unit, included below
//   with no code of its own (as 0x008AC7A0 / 0x00968040). The unit's copy is the one this row grades; the landed callers 0x007FE040 and
//   0x008A9100 emit the same COMDAT (comdat_cmp IDENTICAL), so the link keeps one body. The row's former out-of-line definition on
//   local models was a strong copy of the same symbol (an LNK2005 against those three callers).
#include "../src/compiled/00/74/CTCCreatureGenerator_CreateCreatures_0074b2b0.cpp"
