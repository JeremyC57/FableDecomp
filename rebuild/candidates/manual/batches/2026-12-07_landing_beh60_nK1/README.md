# Landing BEH60 (2026-12-07): 9 new CAIStateGroup tier-1 rows, with the 8 slot respells they need

Fourteen runs land: six slot-respell runs, then eight new-row batches. **11 tier-1 rows are left** (20 at the start of BEH60).

| record | rows | kind |
|---|---|---|
| `..._rK1` / this (nK1) | 0x00934100 IsStillValid (stand-in `_Methods` → the PDB class, `int` → `bool`, const, virtual) and 0x00934920 IsRunnable (access + virtual). T3 nf319 / nf321 retired. New 0x00901FFD MinionKidGroupTag (add-only header change, includer proof 6 / 6) | respell / new x1 |
| `..._rN1` / `_nN1` | 0x0091CC90 Initialise (PDB parameters, on the landed base self) and 0x0091CDC0 IsRunnable leave their stand-in classes. T3 nf320 / nf322 / nF325 retired. New 0x00900B01 MinionReactToNoise | respell / new x1 |
| `..._rB1` / `_nB1` | 0x008FD860 Initialise (`_Retail` stand-in → the PDB class, `long` → `EScriptAIPriority`). New 0x008FF88E BirdFlyToFood | respell / new x1 |
| `..._rG1` / `_nG1` | 0x00920710 IsRunnable (free-function stand-in → the PDB protected virtual). T3 nf324 retired; its table delete moves 0x0085F120 split_fixable → agree_pdb. New 0x00900FFA CreatureGoUnderground | respell / new x1 |
| `..._rW1` / `_nW1` | 0x009429C0 InitCreaturePosition (access, `long` → `bool`, virtual). New 0x00902466 WorkAtSchool and 0x0090248A TellStory (add-only header change, includer proof 6 / 6) | respell / new x2 |
| `..._nI1` | New 0x00902180 MinionSitAtInn: an add-only guard macro lets the row take the base's VIRTUAL_MODEL branch (includer proof 4 / 4; the one static assert pinned at its old line) | new x1 |
| `..._rO1` / `_nO1` | 0x00939060 IsStillValid (access, const, `unsigned char` → `bool`). T3 access4 / nf317 retired. New 0x00902D95 MinionSitOutside | respell / new x1 |
| `..._nE1` | New 0x00902C83 EatAtTavern | new x1 |

The `bool` spellings (`return p && p->f();` at 0x00934100; `if (...) return false; return true;` at 0x00920710 / 0x00939060; the comma operand at
0x009429C0) are byte-driven findings: each is the one spelling VC7.1 compiles to retail's instructions.

## Rulings
1. **R60-1 (coordinator): 0x009032BC JackOfBladesStage3 Alloc stays held, with the condition already set on NF532-4.**
   - The draft passes every gate except pk. Its object gains one pick-any STLport COMDAT, `~vector<CIntelligentPointer<CThing>>` (retail 0x004406D0,
     ours 30 bytes v retail 50), through the implicit inline ~CAIStateGroup_JackOfBladesBase. That is the same FableWin compiland as retail.
   - It may land only if that gained copy is symeq-identical, relocations included, to a copy that a landed object already emits. The copy is then
     listed R42-2 debt (DEBT.tsv) against the shared STLport vector dtor model.
   - Otherwise the shared model is fixed first: 0x004406D0 is itself a landed row whose own source matches retail.
   - A new object carrying a new NEQ shape is R41-1, and this ruling does not waive that.
2. **Strict-header parity (R57-3), checked by the coordinator.** Five respell rows grade HEADER_POLICY under strict headers: 0x00934100, 0x00934920,
   0x0091CDC0, 0x009429C0 and 0x00939060. Their HEAD sources raise the same SHARED_HEADER_AVAILABLE warnings (land_check's HEAD grade logs), so HEAD
   is HEADER_POLICY too. The respells keep HEAD's row-local models; they do not add the policy failure.
3. **Option S (R58-1):** the kept stand-ins link with their new Allocs with 0 LNK2005 (rK1 + nK1, rN1 + nN1). rB1 and rG1 drop their stand-ins.

## Coordinator checks
- The three headers are unchanged since the agent's worktree. The changes are add-only, apart from one static assert pinned at its old line.
- Respell runs (land_check):
  - pre PASS; land 2 / 2 / 1 / 1 / 1 / 1, 0 held.
  - pk OK. The NEQ copies flagged are identical in HEAD's objects, or are gained pick-any copies not leaf-referenced (R524-1).
  - Witness OK.
  - Tracker: exactly the 9 expected moves.
- New rows (R56-2 recipe):
  - `vland --land` strict RELOCATION_MATCH 1 / 1 / 1 / 1 / 2 / 1 / 1 / 1.
  - self_symbols and table lines applied; objcheck9 0 bad on every batch.
  - Bindings multi-check unchanged (22 → 22).
- Derived lines: all 44 of the agent's proposed slot lines were applied (`DERIVED_TABLE_CHANGES_applied.tsv`).
  - All are FableWin PDB spellings; 42 are also in Ego_r.
  - slotscreen found no conflict, no symbol is bound at another address, and there are no `??_E` / `?v0N@` lines.
  - 32 repeat a binding already present (new witness sites); 12 are new.
- Final tracker: exactly the 9 expected moves, with no move from the derived lines. agree_pdb is now 34,092.

## Tier-1 count: 11 left
- Held, 2:
  - 0x009032BC (R60-1).
  - 0x00900D9E MinionLeaveRegion: its slot row 0x0091E4B0 still differs from HEAD in one register choice.
- Not attempted, 9:
  - 0x00902021 PerformAction and 0x0090236E MeleeCombatNearby2.
  - The 4 class-unit rows: 0x0073A2E0, 0x00742710, 0x00744250, 0x00744160.
  - 0x00EE9450, 0x00CD4A60, 0x009D8690.
- The blocker map is in AGENT_NOTES.md.

## Queued (`PRIORITY beh61`, NAME_FIXES_QUEUE)
- 0x00934100's callee binding: the made-up `?CheckValid@CTCCreatureGroupTag@@` should be the PDB `GetTagger`.
- The WorkAtSchool header branch: re-port it onto `CAIStateGroup_WorkBase<CAIStateGroupBase>` (Ego_r RTTI).
- 0x0091CDC0's module label: `...MinionReactToNoiseMethods` should be `CAIStateGroup_MinionReactToNoise`.
