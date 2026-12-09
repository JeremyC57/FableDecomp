# run hover3 (agent DEF65, 2026-12-09): six row-local CModeHoverBase rows onto engine/NCreatureMode_CModeHoverBase.h (PRIORITY beh71 rest)

HAND_TABLE_CHANGES is empty. One header changed (HEADERS/engine/NCreatureMode_CModeHoverBase.h, add-only). No test change, no self respell, no table line. 6 rows, all ACCEPT.
Independent of mainsa / mainsb. Run hover4 carries the identical header file (either order).

| row (self unchanged) | before | after |
|---|---|---|
| 0x00743E20 `?GetAnimFilter@CModeWalkInAllDirections@NCreatureMode@@UBEABVCAnimFilterBase@@XZ` | minimal local CModeHoverBase (opaque members) | shared header; CModeWalkInAllDirections as the landed 0x00744160 declares it |
| 0x007440D0 `?GetAnimFilter@CModeHoverNormal@NCreatureMode@@UBEABVCAnimFilterBase@@XZ` | same | shared header; CModeHoverNormal as the landed 0x00744040 declares it |
| 0x00744250 `?Alloc@CModeHoverNormal@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` | local CModeHoverBase on the containers-free CModeBase view, opaque members | shared header; CModeHoverNormal as 0x00744040 + Alloc |
| 0x008EA500 `?InitialiseMovementSpeeds@CModeHoverBase@NCreatureMode@@AAEXXZ` | row-local CModeHoverBase | shared header, opt-in `FABLE_RETAIL_CMODEHOVERBASE_INITIALISEMOVEMENTSPEEDS` |
| 0x008EA8A0 `?GetMovementSpeed@CModeHoverBase@NCreatureMode@@UBEMABVC3DVector@@0W4EMovementType@@@Z` | local CModeBase / CModeHoverBase (pads), C2DVector, STLport vector / find_if | shared header, opt-in `FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES`; engine/C2DVector.h; stlport/fable_algorithm.h (`FABLE_RETAIL_STLP_FIND_IF_INPUT` + `_RANDOM_ACCESS`) |
| 0x008EA930 `?GetBestHoverState@CModeHoverBase@NCreatureMode@@ABEPBVCHoverState@12@ABVC3DVector@@0@Z` | same | same |

## Header (add-only; logs/ppid.txt: 8 landed includers same, 0 DIFF; control 3 DIFF = the three rows that define an opt-in, 3 same)
- `FABLE_RETAIL_CMODEHOVERBASE_INITIALISEMOVEMENTSPEEDS`: declares the private `void InitialiseMovementSpeeds();` (Ego_r / FableWin AAEXXZ).
- `FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES`: nested CIsValidHoverStateForMovementType {C2DVector MvDir; EMovementType Type} and
  CIsValidHoverStateForVelocity {C2DVector Vel} (std::unary_function<CHoverState,bool>; names from the Ego_r / FableWin `_Find_if` instances; the member names
  are descriptive), `CRadialArea::IsPosInArea(const C2DVector&, bool) const` and the private `GetBestHoverState`. The includer includes engine/C2DVector.h first.
- The two asserts are pinned: `FABLE_STATIC_ASSERT_AT(56, ...)` / `(57, ...)` (lane_merge/pin_asserts.py).
- **The comment lines DEF63 joined are NOT re-wrapped**: wrapping them (or adding an `#include` block near the top) changes clang -E -P's blank-line output for
  four includers (0x00744040, 0x00742290, 0x00744160, 0x008EAC40; no token changes), so ppid would not stay identical. The note is at the end of the header.

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 6 PASS (2 MATCH, 4 RELOCATION_MATCH). Strict: 0x008EA8A0 / 0x008EA930 HEADER_POLICY -> RELOCATION_MATCH PASS; the other four PASS at HEAD and new.
- relsym 0 problems (HEAD, new, after). pk_all (worktree; main + run): no NEQ; 0x008EA8A0 / 0x008EA930 gain 3 NOADDR copies each. Post simulation 0 holds.
- ppcheck 6 same. vtgate2 / vtmi OK x6. purity genuine x6. passchk 0 bad. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- Witness: control 6 / 6 reproduced, 0 rows with a missing pair, no derived line. Tracker against main (fresh before) and at the worktree: no move.

## Tables
SELF_SYMBOLS / TABLE_CHANGES / relabel / CATALOG_CHANGES / T3_PULL: none. No reloc_bindings line deleted or respelt.
