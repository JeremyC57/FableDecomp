# BEH70 run scaff (land_scripted, PRIORITY beh69 DEBT): 3 of the 4 BEH68 scaffolding emitters -> Option S thin rows; LANDS AFTER run scripts

| row | was | now |
|---|---|---|
| 0x00EECEF0 ??0CGlobal_ToggleTimeDisplayScript | placement-new emitter under inline_depth(0) (`Fidelity: scaffolding`) | thin row: `#include` the Alloc 0x00EED060 TU |
| 0x00EED090 ??_GCGlobal_ToggleTimeDisplayScript | thin row of 0x00EECEF0 | thin row of the Alloc 0x00EED060 TU (the ctor row has no code now) |
| 0x00EEAEC0 ??0CExpression_PickpocketScript | scaffolding emitter | thin row of the Alloc 0x00EEB730 TU |
| 0x00EEB760 ??_GCExpression_PickpocketScript | thin row of 0x00EEAEC0 | thin row of the Alloc 0x00EEB730 TU |
| 0x00EE94A0 ??0CExpression_FishScript | scaffolding emitter | thin row of the Alloc 0x00EE9F00 TU |
| 0x00EE9F30 ??_GCExpression_FishScript | thin row of 0x00EE94A0 | thin row of the Alloc 0x00EE9F00 TU |

Selves unchanged; no table, catalog or tracker change. No scaffolding code left in the six rows; the kept BEH68 history comments no longer carry
the `Fidelity: scaffolding` marker text (reworded to "marked as scaffolding then"; comment-only, after grading). No pipeline tool keys on it
(only old agent generators grep it).

## Why this form exists (the BEH68 DEBT condition: "a TU that emits the in-class ctor naturally ... is the owner")
- pk of the HEAD Alloc objects (0x00EED060, 0x00EEB730; before this run): each defines `??0<class>` and `??_G<class>` itself, EQ at the retail
  addresses (0x00EECEF0 / 0x00EED090, 0x00EEAEC0 / 0x00EEB760; runs/scripts/evidence/pk_new_00eed060.tsv / pk_new_00eeb730.tsv, objects EQUAL HEAD): `new <class>(game)` inlines the in-class constructor and VC7.1 still emits the
  constructor and the vtable's ??_G as pick-any COMDATs. Same for Fish (0x00EE9F00 -> 0x00EE94A0 / 0x00EE9F30, logs/pk.txt).
- Option S (GOTCHAS 2026-11-24; the existing 0x00EED090 / 0x00EEB760 / 0x00EE9F30 thin rows): link and census sets take one object per TU, so the
  thin rows' copies of the Alloc are not LNK2005 pairs. Retail order agrees: each class is one compiland (ctor first, Alloc and ??_G last).

## 0x00739E20 ??1CModeBase@CTCCreatureModeManager (the 4th emitter): NOT re-ported, why not
- No row of retail's CModeBase unit emits it: every landed row 0x00739E40 .. 0x00739EE0 (AnimUpdate, GetAnimFilter, OnDeactivate, GetMovementSpeed,
  IsIdleMode, IsAllowingPlayerSpecialMovementMoves, IsRemoveOnDeactivate, ??_G) compiled at HEAD neither defines nor references ??1CModeBase
  (evidence/CMODEBASE_UNIT_EMITTERS.txt). The objects that do emit it (0x008CC310, 0x00863110, 0x00743D40, ...) are other retail compilands (the
  derived modes'), so a thin row there would put 0x00739E20 in the wrong unit. The scaffolding stays until a CModeBase-unit TU is modelled that
  defines the destructor (retail's nine derived destructors call it out of line, which suggests it was not inline in retail's header).

## Gates (new side: thin-row overlay = run scripts' HEADERS + ported Alloc rows; the Fish Alloc is the worktree's)
- vland --recheck-landed new, strict and non-strict: all 6 RELOCATION_MATCH PASS, 0 WARN (logs/vland_new_*.log).
- pk (logs/pk.txt, evidence/pk_new_*.tsv): each row 4 EQ + 1 NOADDR, 0 NEQ. Compared with run scripts' objects (the HEAD these rows land on):
  GAINED only the Alloc (the owner's strong self, EQ at its own address), LOST only the scaffolding helper and placement `operator new` (NOADDR).
  The Fish rows have no HEAD object in that set (their pk GAINED list is the whole Alloc TU; 0 NEQ).
- vtgate2: BAD only for the no-RTTI script vftables (`retail vftable not found`: ??_7 of the 3 classes and CLevelScriptNoMasterBase), the same
  lines as run scripts' HEAD.
- trksim2: no moves. witsim: 0 missing pairs, 0 add lines, 0 slot adds, 0 table lines witnessed.
- land_check pre against the worktree: STOPS on `stale: 2 of 6 orig files` (0x00EECEF0, 0x00EEAEC0), by design: their orig/ and head/payload.json
  are run scripts' rows, the source this run lands on. Re-run pre after run scripts lands; the Fish rows and the two unchanged-before thin rows
  are not stale.
- Sibling heads: land_scripted's stale check globs `<run>/head/payload.json` first, then siblings', with setdefault, so each of scripts / scaff
  uses its own head for the shared addresses (0x00EECEF0, 0x00EEAEC0): landing scripts then scaff passes the check in that order.
