# LF2_CPTRCTOR_1 — six CCountedPointer<T>(T*) constructor selves respelt to their PDB names

Clears six HOLDS items, all `self_respell` from the MC3_CALLBACK_1 report: 0065e1db, 0065e25a, 0065e29d, 007374f0, 00b2e340 and 00ba7cf0.
0x00BA7CF0 was a CODEX reservation; the owner released it at 07:30 (2b4be53836).

The coordinator ruled that no rule 3 pilot slot applies: this is an explicit instantiation of a template from a shared header.
Precedents: LF3_DEFVAL_1, wave 35c, LF4 route A, and 0x00695880.

| Address | Old self (stand-in) | New self | T proof 1: deleter stored (landed row) | T proof 2: PDB | Grade |
|---|---|---|---|---|---|
| 0x0065E1DB | `??0CCountedPointer_0065d263@@QAE@PAX@Z` | `??0?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@PAVCVillageTaskPickCrops@@@Z` | 0x0065D263 `?DeleteData@?$CCountedPointer@VCVillageTaskPickCrops@@@@SIXPAX@Z` | FableWin 0x0216DA72 | RELOCATION_MATCH |
| 0x0065E25A | `??0CCountedPointer_0065d290@@QAE@PAX@Z` | `??0?$CCountedPointer@VCVillageTaskTorch@@@@QAE@PAVCVillageTaskTorch@@@Z` | 0x0065D290 `?DeleteData@?$CCountedPointer@VCVillageTaskTorch@@@@SIXPAX@Z` | FableWin 0x0216DBDD | RELOCATION_MATCH |
| 0x0065E29D | `??0CCountedPointer_0065d29b@@QAE@PAX@Z` | `??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z` | 0x0065D29B `?DeleteData@?$CCountedPointer@VCVillageTaskHorn@@@@SIXPAX@Z` | Ego_r 0x0069F5CC + FableWin 0x0216DCCE | RELOCATION_MATCH |
| 0x007374F0 | `??0CCountedPointer_00736df0@@QAE@PAX@Z` | `??0?$CCountedPointer@VCCombatAbilityData@@@@QAE@PAVCCombatAbilityData@@@Z` | 0x00736DF0 `?DeleteData@?$CCountedPointer@VCCombatAbilityData@@@@SIXPAX@Z` | FableWin 0x02506DF0 | RELOCATION_MATCH |
| 0x00B2E340 | `??0CCountedPointer_00b2de90@@QAE@PAX@Z` | `??0?$CCountedPointer@VCGraphicBankStateBlock@@@@QAE@PAVCGraphicBankStateBlock@@@Z` | 0x00B2DE90 `?DeleteData@?$CCountedPointer@VCGraphicBankStateBlock@@@@SIXPAX@Z` | FableWin 0x02D8ED80 | RELOCATION_MATCH |
| 0x00BA7CF0 | `??0CCountedPointer_00ba7cf0@@QAE@PAUCObject@@@Z` | `??0?$CCountedPointer@VCEngineSimulationBase@@@@QAE@PAVCEngineSimulationBase@@@Z` | 0x00BA7990 `?DeleteData@?$CCountedPointer@VCEngineSimulationBase@@@@SIXPAX@Z` | FableWin 0x02E86190 | RELOCATION_MATCH |

Each row has exactly one distinct T, and its NOTES carry both proofs.

Each row is now:
`#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` + `#include "engine/CCountedPointer.h"` + `class T;` + `template CCountedPointer<T>::CCountedPointer(T*);`
It is the header's in-class constructor. DeleteData is only declared, so its landed row stays the one definition.
The HEAD comment block is kept, with a respell note added.

`#pragma optimize("s",on)` stays only in the three 0x0065E* rows, where the HEAD row already had it. Each of them has an `// Inline-budget:` line.
Retail's body there is 62 bytes. The /O2 instantiation is 78 bytes (DIFFER(78v62) in the probe without the pragma).

The tests are unchanged: they are standalone host models of the same behaviour.

__GATE__

No retail bug.

## Landing
- Queue subject: `land: respell six CCountedPointer<T>(T*) constructor stand-ins as explicit instantiations of the shared header with their PDB names`
- Body: `0x0065E1DB / 0x0065E25A / 0x0065E29D / 0x007374F0 / 0x00B2E340 / 0x00BA7CF0 drop the local {object, block} stand-in selves for template CCountedPointer<T>::CCountedPointer(T*), with T proven twice per row (the stored DeleteData row and the PDB name). All six stay RELOCATION_MATCH; the size pragma is kept only where HEAD had it. Clears six HOLDS self_respell items.`
