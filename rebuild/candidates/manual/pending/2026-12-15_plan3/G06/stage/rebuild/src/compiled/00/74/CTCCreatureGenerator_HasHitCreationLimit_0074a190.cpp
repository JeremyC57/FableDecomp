// Leaf: ?HasHitCreationLimit@CTCCreatureGenerator@@QBE_NXZ
// CTCCreatureGenerator::HasHitCreationLimit() const -- true when the generator's live creatures reach its active-creature limit, when the
// region-wide generated-creature count reaches the region limit, or when it has created its total generation limit (each limit -1 = none)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074A190, length 75 bytes (+ int3 padding). Callees: none.
// Name: Ego_r.pdb 0x0075BD70 / FableWin.pdb 0x0251ACE0 ?HasHitCreationLimit@CTCCreatureGenerator@@QBE_NXZ (public const).
// Globals: the class statics ?RegionCreationLimit@CTCCreatureGenerator@@1JA 0x013824A8 (-1 = none) and
//   ?RegionCreationCount@CTCCreatureGenerator@@1JA 0x013BAD54 (Ego_d; engine/CTCCreatureGenerator.h FABLE_RETAIL_CTCCREATUREGENERATOR_REGIONCREATIONCOUNT).
// Layout: engine/CTCCreatureGenerator.h UNDEAD: CreatedCreatures +0x18 (STLport list), GenParams.ActiveCreatureLimit +0x3c,
//   GenParams.TotalGenerationLimit +0x40, CreationCount +0x84.
// TU (PLAN3 G06): both PDBs list this function in tc_creature_generator.obj with its callers CreateCreaturesUndead 0x0074AF50 and
//   CreateCreatures 0x0074B2B0, whose codegen needs its definition earlier in the same TU (no `mov ecx,esi` before PeekWorld). This row is
//   an Option S thin row of that unit (owner 0x0074B2B0), included below with no code of its own; the body is in the owner, in retail
//   address order. Its former standalone body on a local model, and the header opt-in the two callers used, were three more strong
//   definitions of the same symbol (an LNK2005 among the four objects).
#include "../src/compiled/00/74/CTCCreatureGenerator_CreateCreatures_0074b2b0.cpp"
