# Plan 3 kit N1_B1: ~CGamePlayerInterface and its base destructor take their virtual PDB names, and the CGamePlayerInterface deleting destructor becomes a thin row of its constructor

Staged and gated; nothing is landed. PLAN3 E1, N1 round 12, item 2 (B, first half). This reopens the T3 line nf297 0x00A0D810 (entry 78,
"decision Q2 skipped-port"). That line stopped because a vtable change was out of scope; the E1 unit route now owns that change.

Gated on origin tip 1a5452e200 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_N1_B1_GATES_PASS`.

**Tracker moves: 3** (EXPECTED_MOVES.tsv == tracker, step 8; from a tracker dry run, `logs/TRACKER_DRY.txt`).

| address | from | to |
|---|---|---|
| 0x00446BE0 | split_unknown | agree_pdb |
| 0x00449420 | rtti_identified | agree_pdb |
| 0x00A0D810 | split_fixable | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (N1_B1) | 3 |

No address gains a spelling. 0x004473A0 stays agree_pdb.

**Result: 2 picked, 2 passed, 0 failed, 0 unopened.** The gate ran three times; the first two stops were kit paperwork, not the build:
- Run 1 stopped at 3b: RESIDUAL_OK lines were missing (below).
- Run 2 stopped at 4: the bare `// Leaf: ??1CGamePlayerInterface` failed LANDVERIFY_STRICT_LEAF; it is now completed.

## Evidence (two PDB sources)
- ~CGamePlayerInterface: Ego_r 0x00444060 and FableWin 0x01A977F0 are both `??1CGamePlayerInterface@@UAE@XZ` (public virtual).
- ~CInputProcessManager: Ego_r 0x00B75110 and FableWin 0x0318DC00 are both `??1CInputProcessManager@@UAE@XZ`. The home row 0x00A0D810 already
  defines that spelling (its Leaf).
- The deleting destructor is FableWin `??_GCGamePlayerInterface@@UAEPAXI@Z` (0x01A976A0). Ego_r names the same proc by its vftable-slot alias
  `??_ECGamePlayerInterface@@UAEPAXI@Z` (0x00444EC0), the landed ??_G / ??_E split. The retail body is scalar (`test byte ptr [esp+8],1`),
  so the kind is ??_G.
- Retail vftable 0x01231BDC (RTTI .?AVCGamePlayerInterface@@) has 0x00449420 in slot 0. 0x00449420 calls 0x00446BE0, then
  operator delete.
- Unit: Ego_r (proc 124) and FableWin (proc 2) both list the `scalar deleting destructor` in game_player_interface.obj, together with
  0x004473A0's constructor (Ego_r proc 43, FableWin proc 1).

## Rows
| address | change | proof |
|---|---|---|
| 0x00446BE0 `??1CGamePlayerInterface@@QAE@XZ` -> `??1CGamePlayerInterface@@UAE@XZ` | Edited in place. The local CInputProcessManager and CGamePlayerInterface models declare their destructors `virtual` instead of the `v00` placeholders; nothing else changes. Its Leaf line is completed. | LEAFEQ PASS (296 B, 15 relocations; map `??1CInputProcessManager@@QAE@XZ` -> `@@UAE@XZ`). Its stored vftable's slot 0 is now the deleting destructor, so its pick-any `??_GCGamePlayerInterface` grades EQ at 0x00449420 and is comdat_cmp IDENTICAL to 0x004473A0's. |
| 0x00449420 `?ScalarDeletingDestructor@CGamePlayerInterface@@QAEPAXI@Z` -> `??_GCGamePlayerInterface@@UAEPAXI@Z` | Becomes an Option S thin row of the constructor unit 0x004473A0 (`#include` of its source, no code of its own; both have no catalog flags). The row-local stand-in model is gone. | LEAFEQ PASS (30 B; map `?Dtor@CGamePlayerInterface@@QAEXXZ` -> `??1CGamePlayerInterface@@UAE@XZ`). vtgate2 GATE2 OK. |

- **Why the local model stays at 0x00446BE0:** engine/CGamePlayerInterface.h asserts sizeof 2200, while retail is 0x7E0 (the members end
  at +0x7DC). So the class stays row-local, as at HEAD; the row is listed in HDR_AS_HEAD.txt, and 1e found 0 gained warnings.
  - No shared header is changed, so no opt-in or 4b is needed: the destructor is already declared `virtual ~CGamePlayerInterface();` in
    engine/CGamePlayerInterface.h:26, and 0x004473A0 (on that header) already bound the UAE spelling.
- **Includers:** none of the 2 files is included by a landed source or test (case-insensitive grep). include_gate: 0 changed-path includers.
  The thin row's include of 0x004473A0 is listed, and that file is unchanged.
- **Pending overlap:** no pending kit's FILES.tsv names either file. No shared header is staged.
- **Tests:** unchanged and self-contained.

## Tables
- reloc_bindings (TABLE_CHANGES.tsv):
  - delete `?Dtor@CGamePlayerInterface@@QAEXXZ` at 0x00446BE0 (witness 0x00449420);
  - add `??_GCGamePlayerInterface@@UAEPAXI@Z` at 0x00449420 (witness 0x004473A0);
  - replace `??1CInputProcessManager@@QAE@XZ` -> `@@UAE@XZ` at 0x00A0D810 (witness 0x00446BE0, its only binder).
- Multi-target: 44 -> 44.
- self_symbols: 2 replaced. **Step 3c: 1,027 -> 1,027** (on the pre-E1EN tip; this kit does not touch the one-name-several-addresses set).
- RESIDUAL_OK.tsv (3b), 2 lines:
  - `??1CInputProcessManager@@QAE@XZ`: the census binder is only 0x00446BE0. The text hits are two comments quoting a propagated manifest
    label (0x0083D6D0, 0x00751590), the home 0x00A0D810's own UAE definition, and stub definitions in two self-contained tests.
  - `??1CGamePlayerInterface@@QAE@XZ`: no landed object binds it; the hits are test TUs only.
- Oracle and manifest: 0x00449420's name becomes `` CGamePlayerInterface::`scalar deleting destructor' ``.

## Definer census of the new selves (step 6b hand check; `logs/DEFINER_CENSUS.txt`)
`orphan_check.py --symbols` (patch 01) on the applied tree, one run over all three new spellings (`$S/names14/b1/newselves.txt`:
`??1CGamePlayerInterface@@UAE@XZ`, `??_GCGamePlayerInterface@@UAEPAXI@Z`, `??1CInputProcessManager@@UAE@XZ`; 3,368 candidate objects), found:
- `??_GCGamePlayerInterface@@UAEPAXI@Z`: defined outside the kit only by 0x004473A0, the thin row's parent. Its copy is comdat_cmp
  IDENTICAL to both kit objects' copies.
- `??1CGamePlayerInterface@@UAE@XZ`: **no landed definer outside the kit**; 0x004473A0 only references it (its `??_G` calls it), which is
  the binding this kit resolves. So there is no copy to compare.
- `??1CInputProcessManager@@UAE@XZ`: defined by its home 0x00A0D810 (strong, the table target).
So there are **no DIFFERENT outside copies**. The gate's own 6b agrees: 1 identical pick-any copy, 0 T3 debt.

## Gates (`logs/land_check.log`)
- 1: include_gate 0 not carried. 1e: 0 gained warnings.
- 3: 3 table lines (1 delete, 1 add, 1 replace), misses 0. 3c 1,027 -> 1,027. 3d: 4 symbols leave the tables, 0 landed objects define or
  reference them (3,368 candidates). 3b: 0 residual binders (with RESIDUAL_OK).
- 4: 2 / 2 RELOCATION_MATCH PASS (strict headers + strict leaf).
- 5: pk_all EQ 9, NOADDR 58, **NEQ 0**. No-home copies: 0 stopping, 50 listed (unbooked, unreached; the parent unit's helpers, as at HEAD).
- 6: vtgate2 2 objects. 0x00449420 is OK. 0x00446BE0 matches its VT_ACCEPT line: it is an improvement only. HEAD's BAD slot 0
  `?v00@CGamePlayerInterface@@UAEXXZ` now reads OK (`??_E` slot, ??_G bytes EQ 30). The two remaining BAD lines are the local
  CDiskFileWin32 table's slots 0 and 1, identical to HEAD. Before/after lines are in `logs/vt_00446be0.expected` and the HEAD read in the
  next section.
- 6b: 0 clashes; 2 HEAD debt (0x004473A0's `??0CAFile`, `??0CSavedInputEvent` copies, carried through the thin row); 1 identical pick-any
  copy of a new self.
- 7d: LEAFEQ PASS 2 / 2. 7b owner link: **LNK2005 0; LNK1169 0**; gained 0.
- 8: moves 3 == expected 3; no address gains a spelling.
- **N1_TOOLS3 lines:** NEQ 0; debt copies changed 0; reached no-home copies stopping 0; booked shapes 0; 3d uncleared 0.
- **Rows at or above 0x00840000:** 0 / 2.

## vtgate2 0x00446BE0, HEAD v kit
HEAD:
```
??_7CGamePlayerInterface@@6B@ retail 01231bdc slots 1 BAD
  0 BAD 00449420 ?v00@CGamePlayerInterface@@UAEXXZ want ?ScalarDeletingDestructor@CGamePlayerInterface@@QAEPAXI@Z
```
Kit:
```
??_7CGamePlayerInterface@@6B@ retail 01231bdc slots 1 BAD
  0 OK 00449420 ??_ECGamePlayerInterface@@UAEPAXI@Z ??_G bytes EQ (30)
```
(The table stays BAD only through the RTTI note "our table is short". `??_7CDiskFileWin32@@6B@` is unchanged.)

## T3
- **Strike (coordinator):** nf297 `0x00A0D810` "decision Q2 (as entry 20): the only wrong binder 0x00446BE0 ..." (NF297 entry 78,
  skipped-port). 0x00446BE0 now binds `??1CInputProcessManager@@UAE@XZ`.
- **Reword (coordinator):** the `N1_E1A ... thin-row callee self first: identity` line loses 0x00449420, and 0x00446BE0 leaves its callee
  list. After N1_E1EN and this kit, only 0x00433D19 is left (B's second half, 0x009B02E0).
- **Added (T3_ADD.tsv, 1 line):** n1_b1 `0x00446BE0` "header layout: engine/CGamePlayerInterface.h". The header asserts sizeof 2200: Ego_r's
  type record 0x19EC6 is sizeof 2216, less the four STLport container reductions, and FableWin's 0x1A8B6 is sizeof 2236. Retail TLC is
  0x7E0 = 2016, so 0x00446BE0 keeps its row-local model. Exit: rebase the header on the retail offsets, then move the row onto it.
  (Added after gating, on the coordinator's ruling; step 8b appends it at landing.)

## Landing block
Queue subject: `land: ~CGamePlayerInterface and ~CInputProcessManager take their virtual PDB names and the CGamePlayerInterface deleting destructor becomes a thin row of its constructor (PLAN3 kit N1_B1)`

Body:
> Both PDBs name ~CGamePlayerInterface and ~CInputProcessManager public virtual (UAE). 0x00446BE0's local models now declare both
> destructors virtual in place of their v00 placeholders, so its self becomes ??1CGamePlayerInterface@@UAE@XZ and its stored vftable's
> slot 0 reads the deleting destructor (vtgate2: that line turns OK). 0x00449420 becomes an Option S thin row of the constructor unit
> 0x004473A0 under ??_GCGamePlayerInterface@@UAEPAXI@Z. Every leaf is LEAFEQ-unchanged; NEQ 0, LNK2005 0. Tracker: 3 moves to agree_pdb.
> Coordinator: strike nf297 0x00A0D810.
