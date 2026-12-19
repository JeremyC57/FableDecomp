# MC3_DELDATA_2: six CCountedPointer<T>::DeleteData instantiations, with their callers respelt off the free stand-ins

Missing-code kit (MC3 track, small referenced units in `LEFT_SMALL.tsv`). 6 new rows, all plain C++, graded MATCH, tests PASS.
6 landed callers are respelt in place: same bytes, still RELOCATION_MATCH.

## Rows
| row | T | len | caller (respelt) |
|---|---|---|---|
| 0x0065D263 | CVillageTaskPickCrops | 11 | 0x0065E1DB |
| 0x0065D290 | CVillageTaskTorch | 11 | 0x0065E25A |
| 0x0065D29B | CVillageTaskHorn | 11 | 0x0065E29D |
| 0x00736DF0 | CCombatAbilityData | 11 | 0x007374F0 |
| 0x00B2DE90 | CGraphicBankStateBlock | 11 | 0x00B2E340 |
| 0x00BA7990 | CEngineSimulationBase | 11 | 0x00BA7CF0 |

- Each row is `template void FABLE_FASTCALL CCountedPointer<T>::DeleteData(void*);` over engine/CCountedPointer.h and the shared
  `engine/<T>.h` model. The body is `delete static_cast<T*>(data)` through T's virtual destructor.
- Names: every spelling is a FableWin.pdb public, one PDB, used as proven (owner rule 2026-11-30).
- CCombatAbilityData needs the
  CDefStringTable / CCharString opt-ins its CDefString member requires.

## Held from this batch
- 0x00A5FB70 CCountedPointer<CJoystick>::DeleteData matches (MATCH, slot 9 with FABLE_RETAIL_CJOYSTICK_VIRTUALS), but it is held. The landed
  0x00A60050 CInputManagerDX ctor models CJoystick locally (destructor only), so it emits a pick-any DeleteData<CJoystick> that calls slot 0. Its code
  references that copy, so step 6b stops ("fix it now"). Adding the DECL_ONLY opt-in to 0x00A60050 makes it an owner, and strict step 4 then rejects its 8
  local models (SHARED_HEADER_AVAILABLE). The fix is a full retype of 0x00A60050 onto the shared input headers.

## Caller respell (folded per the 2026-12-19 ruling: spelling only, same bytes)
- Each caller's count block stored a free stand-in `?Destroy_<addr>@@YIXPAX@Z` / `?CountedDestroy_<addr>@@YIXPAX@Z`. It now stores
  `&CCountedPointer<T>::DeleteData`, declared by engine/CCountedPointer.h under `FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` with T only
  forward-declared. This is the same pattern as the landed 0x0065E198 (NF282).
- The callers' own leaves are unchanged (OWNERS.tsv). reloc_bindings: each stand-in line is deleted and the PDB spelling added with the
  same target and witness (TABLE_CHANGES.tsv).

## Gate notes
- Tracker: 6 expected moves standin -> agree_pdb (EXPECTED_MOVES.tsv).

## Landing
- Queue subject: `land: MC3_DELDATA_2, six CCountedPointer<T>::DeleteData instantiations get manifest rows and byte-matching sources, and their callers bind the PDB spelling, 6 rows (missing-code kit MC3_DELDATA_2)`
- Body: `The landed CCountedPointer<T>(T*) constructors of CVillageTaskPickCrops, CVillageTaskTorch, CVillageTaskHorn, CCombatAbilityData, CGraphicBankStateBlock and CEngineSimulationBase store a per-type deleter that had no manifest line, so they bound free stand-ins. Each new row emits the static member by explicit instantiation on engine/CCountedPointer.h over the shared class header (6 MATCH, tests PASS; FableWin spellings). The 6 callers are respelt to &CCountedPointer<T>::DeleteData in the NF282 pattern (same bytes, RELOCATION_MATCH), and reloc_bindings swaps the stand-in spellings for the PDB ones.`
