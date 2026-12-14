# Pass 33 rows, kit g14: 0x00745840 and 0x009397E0 cleared of LNK2005 (6 owners ported onto shared headers) (2026-12-14)

Staged and gated; nothing landed. Base: HEAD d4bcd276d5 (g05, g06, g07 landed). The kit shares no file with g13, so they land in any
order. Gated by `land_check.sh` on a clean worktree at that HEAD (log `logs/land_check.log`). No script from the Codex package was run.

## What this kit does
Pass 33 RECONCILE held these two rows as "row-side removal of the local body DIFFERs" (0x00745840 DIFFER(1063v1068), 0x009397E0
DIFFER(575v571)), with one LNK2005 owner each. In the joint link of kit g13 more owners showed up:
- 0x00745840 also emits IsAwareOfThing, IsAwarenessOfThingDirect and GetPItem.
- 0x009397E0 also emits SetAsPerformAction.

Route R-LNK2005-HEADER, as in g13: each owner's definition moves onto a shared header, and the owner emits it pick-any through an
anonymous-namespace self-address helper (`Fidelity: scaffolding, not retail`). The held rows keep the bodies visible, which they need.

| Owner | Symbol it now emits pick-any | Body | Held row |
|---|---|---|---|
| 0x00643B3B | `?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ` | new `engine/CTCPerceiveThingIsAwareOfThing.h` (the held row's `optimize("s")` wrapper, as size-pragma scaffolding: the owner's catalog flags carry /Os) | 0x00745840 |
| 0x007446A0 | `?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ` | new `engine/CTCPerceiveThingGetPerceivedThing.h` | 0x00745840 |
| 0x00744430 | `?IsAwarenessOfThingDirect@CTCPerceiveThing@@QBE_NXZ` | held row's prelude (engine/CTCPerceiveThing.h in-class body) | 0x00745840 |
| 0x00A01B50 | `?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ` | held row's prelude (engine/CBaseIntelligentPointerAccess.h) | 0x00745840 |
| 0x00497890 | `?GFROR13@@YIJK@Z` | new `engine/GFROR13Inline.h` (the inline definition over the shared GF_ROR13 helper; neither row spells `__asm`) | 0x009397E0 |
| 0x00860130 | `?SetAsPerformAction@CBrainOutput@@QAEXABVCCreatureActionBase@@@Z` | held row's prelude (engine/campfire_types.h) | 0x009397E0 |

- The prelude ports take the held row's text before its function: comments, the `FABLE_MODEL_00745840` wrapper and the row-local inline
  block are dropped. For 0x009397E0 the cut is at its anonymous-namespace globals.
- The three new headers are add-only files: no existing header or includer changes. The held rows replace their row-local copies with
  includes of them.
- Owner Leaf lines become full symbols. 0x00497890's was `GFROR13` and is now `?GFROR13@@YIJK@Z`, for strict leaf on an object that
  also carries the helper.

## Rows
| Row | Catalog name | Leaf | Codex source (edit) | Grade (strict) | Flags |
|---|---|---|---|---|---|
| 0x00745840 | `CTCPerceiveThing::DrawPreparePrimitivesForRendering` | `?DrawPreparePrimitivesForRendering@CTCPerceiveThing@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `rows/00745840` (local IsAwareOfThing / GetPerceivedThing -> two includes) | RELOCATION_MATCH PASS | /Gr |
| 0x009397E0 | `CAIStateGroup_SitRoundCampfire::OnReplace` | `?OnReplace@CAIStateGroup_SitRoundCampfire@@UAEXXZ` | `rows/009397e0` (local GFROR13 -> include) | RELOCATION_MATCH PASS | - |

2 manifest names relabelled (0x00745840 from `CTCPerceiveThing::vfunc_11`). No new start, no extent gap.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 8 / 8 (2 rows + 6 owners) MATCH or RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged file |
| pk_all `--leaf` | EQ 31, NOADDR 74, **NEQ 0 gained** |
| vtgate2 | 1 object, GATE2 OK |
| Real VC7.1 link, rows | 2 row objects + 24 landed definers v the definers alone: 4 v 2 lines, **0 new LNK2005 symbols** (the extra lines report symbols the definers already clash on) |
| Real VC7.1 link, owners | 6 new owner objects + 4 definers v the HEAD owner objects + the same: 2 v 2 lines, **0 gained** |
| Tracker | 2 moves == `EXPECTED_MOVES.tsv` (both rows `-` -> agree_pdb) |
| Table | 2 adds, 0 misses |
| Booking | UNMATCHED_ROWS -2, UNMATCHED_NOW -2, RESERVED marked 2 |

Last line of a passing run: `P33_G14_GATES_PASS`.
