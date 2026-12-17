# PLAN5 kit P4A_TR1: the CPersistContext::Transfer<T> unit, 96 tracker moves (coordinator ruling on the Transfer<>() unit, (a) and (b))

Staged and gated; nothing is landed. PLAN5 agent A, round 15. Every decision is in `DECISIONS.tsv` (96 lines; `decisions_check.py --pending
--rows rows.txt`: all pass, COVERAGE included: all 135 rows that bind the decided addresses are owners).

- Gated on origin tip 05816006b7 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_TR1_GATES_PASS`.
- **Queue subject:** `land: CPersistContext::Transfer<T> one-argument bodies named as best-evidence template spellings and 33 binders respelt onto them, 96 tracker moves (PLAN5 kit P4A_TR1)`
- **Body:** `(a) 33 binders call the landed one-argument template spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z instead of stand-in or non-template overloads (proved by leafeq, step 7d); two E3 binders (0x00452DF1 CAbilityDef::Transfer, 0x004DEDAC CWallMountEffectsDef::Transfer) also move onto their two-PDB virtual member spellings. (b) 94 DESCRIPTIVE lines (basis best-evidence): the PDB names Transfer<T>(const char*,T&) but the retail bodies take only the value (ret 4) and push "" for CheckCRC, so the PDB signature cannot reproduce the bytes. 44 reloc_bindings lines (34 replace, 10 delete). 2 T3 lines (the family line and 0x0045228F).`

## Tracker moves
**Tracker moves: 96.** EXPECTED_96.tsv equals the tracker dry run (`logs/TRACKER_DRY.txt`, every address listed there); step 8 checks it. No address gains a spelling.

| kind | from | to | count |
|---|---|---|---|
| F1 one-argument template selves (descriptive line) | agree_unverified | agree_descriptive | 52 |
| C7 targets (binders respelt + descriptive line) | split_unknown | agree_descriptive | 42 |
| E3 binders onto their PDB virtual member | rtti_identified | agree_pdb | 2 |
| **per kit** | | | **96** |

## Why leafeq and not objeq_rename (the coordinator asked for objeq_rename)
A VC7.1 call to a member template emits `/alternatename:<template symbol>=<non-template symbol>` in `.drectve`, so a whole-object
objeq_rename of a binder that moves from a non-template callee to a template one fails on `.drectve` alone. Each binder is proven with
leafeq instead (step 7d: the graded COMDAT recompiled from the new text equals HEAD's, size, characteristics, bytes and relocations, under
the old -> new map lines of `LEAFEQ.tsv`). `RENAME.tsv` is empty on purpose. Lane results: 33 / 33 LEAFEQ PASS, no defined-symbol change,
undefined-symbol changes exactly the map pairs. 0x00452DF1 needs the R1c alignment accept (head .text align 16, new align 1; retail
0x00452DF1 is odd).

## Binders (33 changed owners)
- 31 from the binding table's witnesses (stand-in callees such as `?Transfer_004dedda@CPersistContext@@`, `?Xfer_00459363@`, `?Accept@CTransferData@@`,
  `?TransferBinary@CPersistContext@@QAEXPAJ@Z` / `PAM`, and non-template overloads `?Transfer@CPersistContext@@QAEXAA...@Z`).
- 2 found by compiling the HEAD objects of all 135 coverage rows (unrecorded bindings of non-template overloads): 0x004DDE50 and 0x004DF050
  (float, 0x00431061). The others reference no old spelling of a decided address; they are carried as owners for COVERAGE.
- **0x0045228F (CDefString) left out** (g2, step 3d): row 0x007E1E30 defines the non-template `?Transfer@CPersistContext@@QAEXAAVCDefString@@@Z`
  inline, so its binders 0x00463BFF / 0x00458D6F / 0x004E5D08 stay as at HEAD; T3_ADD line.
- 0x00455588: the category enum is wrapped in `namespace NInventory` (the target 0x004555F8 self and the PDB scope).
- 0x004558DF: both `TransferBinary(long*)` / `TransferBinary(float*)` stand-ins become the template (map lines `PAJ -> ??$Transfer@J@`, `PAM -> ??$Transfer@M@`).
- **E3 (2 tracker moves):** 0x00452DF1 `?Transfer@CAbilityDef@@UAEXAAVCPersistContext@@@Z` (Ego_r 0x00457F5B, FableWin 0x0194EAC3; RTTI CAbilityDef
  0x012328E4 slot 18; uses engine/CPersistContext.h) and 0x004DEDAC `?Transfer@CWallMountEffectsDef@@UAEXAAVCPersistContext@@@Z` (Ego_r 0x004F706D,
  FableWin 0x01BB8B1E; RTTI 0x0123D74C slot 18), PDB member layouts. Old stand-in selves in `RENAMED.tsv`; their standalone tests are unchanged.
- 0x004DDEAA (CHeroDef) and 0x004DE545 (CGiftDef) keep their selves (headers exist for those classes); only their callees change.

## Descriptive lines (94)
One `add` line per one-argument template spelling, F1 records and C7 targets alike (0x0045C8D3 already has a `style` line of this family). Basis
`best-evidence:CPersistContext::Transfer<T> one-argument body`; each note names whether the named PDB form exists for that type: Ego_r +
FableWin 18, FableWin only 42, no PDB name set 34 (the family name is still the PDB CPersistContext::Transfer<T>).
Left out: C5 0x004792CF (`std::list<COpinionTransientOffset>`, a std-variant question) and the B6d script rows (two- and three-argument forms).

## Leaf lines (13 owners, comment only)
Strict-leaf regrade (step 4) needs a full `// Leaf:` line: 0x004715AB and 0x004ECB4D get one inserted, and 0x00632260 / 0x00632340 / 0x00632420 /
0x00632500 / 0x006325E0 / 0x006326C0 / 0x00671C10 / 0x00671CF0 / 0x00671DD0 / 0x00671EB0 / 0x00671F90 / 0x00676740 have their bare `// Leaf: Transfer`
completed to the self symbol already in self_symbols.tsv. Their objects are unchanged (46 staged files: 33 binders + 13 Leaf-only).

## Census, headers
- Step 3b: `RESIDUAL_OK.tsv` (29 lines). The text scan of `CPersistContext::Transfer` matches 754 files, so the non-template old spellings
  carry the object-level proof above; the stand-in hits are standalone tests.
- `HDR_AS_HEAD.txt`: the 87 owners whose shared-header warnings are as at HEAD (no row gains one; 0x00452DF1 includes engine/CPersistContext.h
  instead of a local class).

## Findings / T3
- `FINDINGS.md` (for FINDINGS_LOG at landing), T3_ADD family line plan5_P4A_TR1.

## Gate history
- g1 (tip 7185f1f74a) stopped at step 4: 15 LEAF_MISMATCH lines from bare or missing `// Leaf:` lines (fixed above).
- At tip e697ef7074 the table also binds `?TransferBinary@CPersistContext@@QAEXPAM@Z` at 0x00431061 (witness 0x004558DF); the kit deletes that pair
  too.
- g2 stopped at step 3d: 0x007E1E30 defines the non-template CDefString transfer inline; 0x0045228F and its three binders came out (96 moves).
- g3 is the gated run (`logs/land_check.log`).
