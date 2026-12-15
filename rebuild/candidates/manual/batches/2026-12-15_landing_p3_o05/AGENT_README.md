# Plan 3 kit o05: ~CIsThingConscious 0x00EF7AB0 takes the pick-any form under the interim rule for unreferenced destructor copies

Staged and gated; nothing landed. One landed row changes: 0x00EF7AB0 `NScript::CIsThingConscious::~CIsThingConscious()`
(`??1CIsThingConscious@NScript@@UAE@XZ`, Ego_r + FableWin). Its strong definition clashed (LNK2005) with the pick-any copies that 43 landed
header users emit. The row now defines the destructor as an inline and adds a scaffolding helper, under the EXTRA_RULES entry
"Unreferenced non-identical pick-any copies of an inline virtual destructor" (ec1b6f79e0, tightened in f67c691851). No table change and
0 tracker moves. Gated by `land_check.sh` (`logs/GATED_AT.txt`); a passing run ends with `ADV_O05_GATES_PASS` (`logs/land_check.log`).

## Why the copies exist and cannot go
- **The VC7.1 rule** (`evidence/vc71_probe/`): a unit that destroys an object by value, as a temporary or a named local, emits an
  out-of-line copy of its inline virtual destructor, even when every use is inlined. Only a `new`-only unit emits none. The copy is
  referenced only by its own `.debug$F` record.
- **The emitters' copies** are 25 or 14 bytes: CScriptThing's destructor is out of line in those units, and retail's leaves there match
  with it out of line. The home sees ~CScriptThing inline, so its copy is retail's 84 bytes.
- **No spelling removes a copy without changing a graded leaf** (`evidence/PROBES.md`, rerun with FABLE_ROOT on the worktree, with an
  overlay positive control):
  - an inline ~CScriptThing changes the leaves;
  - an in-class destructor still emits the copy;
  - a non-inline destructor would turn the expansion into a call, and retail has no call to 0x00EF7AB0 from 0x00CD.. to 0x00E7...

## The referrer proof (`evidence/NO_REFERRER.tsv`)
Every relocation to each emitter's copy was listed with llvm-objdump and again with the shared COFF reader (`shared_gates.coff`). The two
listings agree on all 43 rows:
- **34 rows:** `.debug$F` only.
- **9 rows** (00d3e2e0, 00d62480, 00d9f270, 00daf080, 00db5330, 00db97a0, 00dbb310, 00dc4d70, 00dc5f80): `.debug$F`, plus the row's own
  pick-any `??_GCIsThingConscious@NScript@@UAEPAXI@Z` (REL32 at +0x4).
  - That ??_G is itself referenced only by its `.debug$F`. It is reached from the row's pick-any `??_7CIsThingConscious@NScript@@6B@`
    through the `??_E` weak alias.
  - Every emitter's ??_7 is comdat_cmp IDENTICAL to the home's (43 / 43), so the leaf's vptr store resolves to identical data whichever
    copy is kept.

## What the link keeps
Catalog order is the order the build links row objects. The home 0x00EF7AB0 is entry 28,904; every one of the 43 emitters comes after it,
and the home is also the first of the 51 objects that define the ??_G. So the link keeps the home's 84-byte ??1 and the home object's ??_G.
- **The home's ??_G in the new form:** comdat_cmp IDENTICAL to its HEAD self (30 bytes). It differs from the graded ??_G row 0x00CDDB10
  (45 bytes); that is pre-existing debt, unchanged by this kit (FINDINGS o05-1).
- **An address-ordered link would take both the ??_G and the ??1 from an emitter** (0x00CD.. first), so 0x00EF7AB0 would lose its body.
  This port relies on catalog order, and `shared_gates.py linkorder` gates it.

## Changes
| row | change | proof |
|---|---|---|
| 0x00EF7AB0 | `inline NScript::CIsThingConscious::~CIsThingConscious() {}` on engine/CIsThingConscious.h, with ~CScriptThing inline as before. The helper `ReferenceIsThingConsciousDtor` (anonymous namespace, `Fidelity: scaffolding`, never called) destroys an object in place so the unit emits the pick-any COMDAT | LEAFEQ v HEAD 84 bytes / 5 relocations; the object defines exactly HEAD's symbols plus the helper |

## Booked (`T3_ADD.tsv`, 62 lines)
- 43 `pick-any debt (copy)` lines for the ??1 copies (home 0x00EF7AB0, one emitter each, with its relocation listing).
- 9 `pick-any debt (copy)` lines for the nine rows' ??_G referrers.
- 10 `header port` lines for the rows that model the destructor as non-virtual (FINDINGS o05-2).
- linkorder with the 52 debt lines added, against the current baseline: 0 new pairs (`logs/linkorder.txt`).

## Gates (`logs/land_check.log`, origin f67c691851)
| gate | result |
|---|---|
| regrade | 1 / 1 RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| leaf equality | LEAFEQ PASS 0x00EF7AB0, 84 bytes / 5 relocations v HEAD |
| deleting destructor kept by the link | home ??_G new v HEAD IDENTICAL; v graded 0x00CDDB10 DIFFERENT (30 v 45, pre-existing) (`logs/COMDAT_CMP_G.txt`) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 object, OK |
| owner link 7b | home + 43 emitters: HEAD 45 LNK2005 lines (the destructor against each emitter, plus 2 CTimer lines between two emitters); after: the 2 CTimer lines only (pre-existing, 0x00D3E2E0 v 0x00DB5330, not this kit's); 0 gained |
| T3 + linkorder | 62 lines booked; linkorder on the booked queue: 0 new pairs (24 baseline pairs as before) (`logs/linkorder.txt`) |
| residual-binder census | no table change |
| tracker | 0 moves, as expected |

## Findings (`FINDINGS.tsv`)
o05-1: the pre-existing ??_G order debt, with its 14 would-be linkorder pairs (not booked; sent to the coordinator). o05-2: the 10
non-virtual models. o05-3: ~CScriptThing 0x004AA840 bound under six spellings. o05-4: the VC7.1 emission rule.

## Landing
Independent of the other kits. The n09 CIsThingConscious ports (0x00D22F30, 0x00DB7E10, 0x00DB80C0) stay held until this lands.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o05 \
      "land: ~CIsThingConscious 0x00EF7AB0 takes the pick-any form under the interim rule for unreferenced destructor copies, clearing its LNK2005 lines (plan 3 kit o05)" \
      "EXTRA_RULES f67c691851: 43 emitters' unreferenced copies and 9 ??_G referrers booked as T3 debt under linkorder; LEAFEQ 84 bytes."
