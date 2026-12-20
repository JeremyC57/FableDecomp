# LF2_CPTRCTOR_1 — four CCountedPointer<T>(T*) constructor selves respelt to their PDB names

Clears four HOLDS items, all `self_respell` from the MC3_CALLBACK_1 report: 0065e25a, 007374f0, 00b2e340 and 00ba7cf0.
0x0065E1DB and 0x0065E29D left this kit (LF6 re-gate, 2026-12-19): gate step 6b found their callers 0x0065B854 / 0x0065BE6C define
pick-any copies of the same constructors that comdat_cmp reads DIFFERENT (65 v 62 bytes), so they wait for a caller-side fix.
0x00BA7CF0 was a CODEX reservation; the owner released it at 07:30 (2b4be53836).

The coordinator ruled that no rule 3 pilot slot applies: this is an explicit instantiation of a template from a shared header.
Precedents: LF3_DEFVAL_1, wave 35c, LF4 route A, and 0x00695880.

| Address | Old self (stand-in) | New self | T proof 1: deleter stored (landed row) | T proof 2: PDB | Grade |
|---|---|---|---|---|---|
| 0x0065E25A | `??0CCountedPointer_0065d290@@QAE@PAX@Z` | `??0?$CCountedPointer@VCVillageTaskTorch@@@@QAE@PAVCVillageTaskTorch@@@Z` | 0x0065D290 `?DeleteData@?$CCountedPointer@VCVillageTaskTorch@@@@SIXPAX@Z` | FableWin 0x0216DBDD | RELOCATION_MATCH |
| 0x007374F0 | `??0CCountedPointer_00736df0@@QAE@PAX@Z` | `??0?$CCountedPointer@VCCombatAbilityData@@@@QAE@PAVCCombatAbilityData@@@Z` | 0x00736DF0 `?DeleteData@?$CCountedPointer@VCCombatAbilityData@@@@SIXPAX@Z` | FableWin 0x02506DF0 | RELOCATION_MATCH |
| 0x00B2E340 | `??0CCountedPointer_00b2de90@@QAE@PAX@Z` | `??0?$CCountedPointer@VCGraphicBankStateBlock@@@@QAE@PAVCGraphicBankStateBlock@@@Z` | 0x00B2DE90 `?DeleteData@?$CCountedPointer@VCGraphicBankStateBlock@@@@SIXPAX@Z` | FableWin 0x02D8ED80 | RELOCATION_MATCH |
| 0x00BA7CF0 | `??0CCountedPointer_00ba7cf0@@QAE@PAUCObject@@@Z` | `??0?$CCountedPointer@VCEngineSimulationBase@@@@QAE@PAVCEngineSimulationBase@@@Z` | 0x00BA7990 `?DeleteData@?$CCountedPointer@VCEngineSimulationBase@@@@SIXPAX@Z` | FableWin 0x02E86190 | RELOCATION_MATCH |

Each row has exactly one distinct T, and its NOTES carry both proofs.

Each row is now:
`#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` + `#include "engine/CCountedPointer.h"` + `class T;` + `template CCountedPointer<T>::CCountedPointer(T*);`
It is the header's in-class constructor. DeleteData is only declared, so its landed row stays the one definition.
The HEAD comment block is kept, with a respell note added.

`#pragma optimize("s",on)` stays only in the 0x0065E25A row, where the HEAD row already had it. It has an `// Inline-budget:` line.
Retail's body there is 62 bytes. The /O2 instantiation is 78 bytes (DIFFER(78v62) in the probe without the pragma).

The tests are unchanged: they are standalone host models of the same behaviour.

Tracker moves (EXPECTED_MOVES.tsv): 0x0065E25A and 0x007374F0 split_fixable -> agree_pdb; 0x00BA7CF0 split_unknown -> split_fixable (its
callers still bind the made-up ??0SimulationPointer@@QAE@PAVCEngineSimulationBase@@@Z at it, an alias line).

Gated at 6179898d91: `KIT_LF2_CPTRCTOR_1_GATES_PASS` (`logs/land_check.log`). Step 5 pk_all NEQ 0; step 6b 4 row objects, 0 clashes (the two rows whose callers held DIFFERENT copies left the kit); step 7b owner link 0 LNK2005; step 8 moves 3 expected 3.

No retail bug.

## Landing
- Queue subject: `land: respell four CCountedPointer<T>(T*) constructor stand-ins as explicit instantiations of the shared header with their PDB names`
- Body: `0x0065E25A / 0x007374F0 / 0x00B2E340 / 0x00BA7CF0 drop the local {object, block} stand-in selves for template CCountedPointer<T>::CCountedPointer(T*), with T proven twice per row (the stored DeleteData row and the PDB name). All four stay RELOCATION_MATCH; the size pragma is kept only where HEAD had it. Clears four HOLDS self_respell items.`
