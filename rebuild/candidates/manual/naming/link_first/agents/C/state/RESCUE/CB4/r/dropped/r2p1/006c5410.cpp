// CWitnessesSearchingDeed::CWitnessesSearchingDeed(long handle, EOpinionDeedType type, CThingAICreature* recipient, EOpinionPostDeedType postType, CFaction* faction, bool reverseFactionSearch) -- an opinion deed waiting for witnesses: handle, deed type, the recipient (intelligent pointer), post type, faction and the reverse-faction-search flag
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C5410, 73 bytes (+7 int3 padding), thiscall, `ret 18h`.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::SetPItem 0x00A01B90 (names as the landed
//   CThingSoundEmitter::~CThingSoundEmitter 0x00836A50); CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0.
// Shape: init list; the pointer member's inline ctor runs the base ctor out of line, stores its own vtable, then
//   SetPItem(recipient). No EH frame (the deed is built in a TU without /EHsc).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007bb1f0/respell/006c5410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0CWitnessesSearchingDeed@@QAE@JW4EOpinionDeedType@@PAVCThingAICreature@@W4EOpinionPostDeedType@@PBVCFaction@@_N@Z
// Unit (2026-12-24): constructor and user 0x006C6990 come from the same object file in the PDBs (tc_hero_opinion_deed_log.obj); that file holds the class and this constructor's body, which the compiler has to see there; no code of its own.
#include "../src/compiled/00/6c/CTCHeroOpinionDeedLog_PostDeed_006c6990.cpp"
