# Coordinator rulings (2026-12-02): C16

- **C16-R1: denied. Hold 0x00845270 (u27).**
  - The respelled ctor call still reaches PCreature through the row-local `CBaseIntelligentPointer::operator CThing*()`. That stand-in conversion is not in any PDB set (`??BCBaseIntelligentPointer@@QBEPAVCThing@@XZ`). It is stand-in debt (NF105, T3 nf297 line 383), the same as C11-R2. It is not a rename, so C03-2 / R522-7 do not cover it.
  - engine/CCreatureActionBase.h:316 types PCreature as `CIntelligentPointer<CThingCreatureBase>`, and engine/CIntelligentPointer.h provides `operator*`. The row waits for a port onto those headers. Then the ctor respell lands with it.
  - Pulled from the batch at landing, following the porter's drop list (rows.txt / RESULTS / UNITS / SELF_SYMBOLS / head payload, the two 0084aee0 TABLE_CHANGES lines, EXPECTED_MOVES 0x0084AEE0, T3 nf297 line 383 kept open).
- The other five rows land (verifier may_land).
