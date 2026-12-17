# PLAN5 kit P4A_TR1: the CPersistContext::Transfer<T> unit, MOVES tracker moves (coordinator ruling on the Transfer<>() unit, (a) and (b))

Staged and gated; nothing is landed. PLAN5 agent A, round 15. Every decision is in `DECISIONS.tsv` (97 lines; `decisions_check.py --pending
--rows rows.txt`: all pass, COVERAGE included: all 135 rows that bind the decided addresses are owners).

- Gated on origin tip GATEDAT (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_TR1_GATES_PASS`.
- **Queue subject:** `land: CPersistContext::Transfer<T> one-argument bodies named as best-evidence template spellings and 36 binders respelt onto them, MOVES tracker moves (PLAN5 kit P4A_TR1)`
- **Body:** `(a) 36 binders call the landed one-argument template spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z instead of stand-in or non-template overloads (proved by leafeq, step 7d); two E3 binders (0x00452DF1 CAbilityDef::Transfer, 0x004DEDAC CWallMountEffectsDef::Transfer) also move onto their two-PDB virtual member spellings. (b) 94 DESCRIPTIVE lines (basis best-evidence): the PDB names Transfer<T>(const char*,T&) but the retail bodies take only the value (ret 4) and push "" for CheckCRC, so the PDB signature cannot reproduce the bytes. 44 reloc_bindings lines (34 replace, 10 delete). 1 T3 family line.`

## Tracker moves
TABLE

## Why leafeq and not objeq_rename (the coordinator asked for objeq_rename)
A VC7.1 call to a member template emits `/alternatename:<template symbol>=<non-template symbol>` in `.drectve`, so a whole-object
objeq_rename of a binder that moves from a non-template callee to a template one fails on `.drectve` alone. Each binder is proven with
leafeq instead (step 7d: the graded COMDAT recompiled from the new text equals HEAD's, size, characteristics, bytes and relocations, under
the old -> new map lines of `LEAFEQ.tsv`). `RENAME.tsv` is empty on purpose. Lane results: 36 / 36 LEAFEQ PASS, no defined-symbol change,
undefined-symbol changes exactly the map pairs. 0x00452DF1 needs the R1c alignment accept (head .text align 16, new align 1; retail
0x00452DF1 is odd).

## Binders (36 changed owners)
- 32 from the binding table's witnesses (stand-in callees such as `?Transfer_004dedda@CPersistContext@@`, `?Xfer_00459363@`, `?Accept@CTransferData@@`,
  `?TransferBinary@CPersistContext@@QAEXPAJ@Z` / `PAM`, and non-template overloads `?Transfer@CPersistContext@@QAEXAA...@Z`).
- 4 found by compiling the HEAD objects of all 135 coverage rows (unrecorded bindings of non-template overloads): 0x004DDE50 (float,
  0x00431061), 0x004DF050 (float, 0x00431061), 0x00458D6F and 0x004E5D08 (CDefString, 0x0045228F). The other 99 coverage rows reference no
  old spelling; they are carried unchanged as owners for COVERAGE.
- 0x00455588: the category enum is wrapped in `namespace NInventory` (the target 0x004555F8 self and the PDB scope).
- 0x004558DF: both `TransferBinary(long*)` / `TransferBinary(float*)` stand-ins become the template (map lines `PAJ -> ??$Transfer@J@`, `PAM -> ??$Transfer@M@`).
- **E3 (2 tracker moves):** 0x00452DF1 `?Transfer@CAbilityDef@@UAEXAAVCPersistContext@@@Z` (Ego_r 0x00457F5B, FableWin 0x0194EAC3; RTTI CAbilityDef
  0x012328E4 slot 18; uses engine/CPersistContext.h) and 0x004DEDAC `?Transfer@CWallMountEffectsDef@@UAEXAAVCPersistContext@@@Z` (Ego_r 0x004F706D,
  FableWin 0x01BB8B1E; RTTI 0x0123D74C slot 18), PDB member layouts. Old stand-in selves in `RENAMED.tsv`; their standalone tests are unchanged.
- 0x004DDEAA (CHeroDef) and 0x004DE545 (CGiftDef) keep their selves (headers exist for those classes); only their callees change.

## Descriptive lines (94)
One `add` line per one-argument template spelling, F1 records and C7 targets alike (0x0045C8D3 keeps its existing `style` line). Basis
`best-evidence:CPersistContext::Transfer<T> one-argument body`; each note names whether the named PDB form exists for that type: Ego_r +
FableWin 18, FableWin only 43, no PDB name set 34 (the family name is still the PDB CPersistContext::Transfer<T>).
Left out: C5 0x004792CF (`std::list<COpinionTransientOffset>`, a std-variant question) and the B6d script rows (two- and three-argument forms).

## Census, headers
- Step 3b: `RESIDUAL_OK.tsv` (29 lines). The text scan of `CPersistContext::Transfer` matches 754 files, so the non-template old spellings
  carry the object-level proof above; the stand-in hits are standalone tests.
- `HDR_AS_HEAD.txt`: the 87 owners whose shared-header warnings are as at HEAD (no row gains one; 0x00452DF1 includes engine/CPersistContext.h
  instead of a local class).

## Findings / T3
- `FINDINGS.md` (for FINDINGS_LOG at landing), T3_ADD family line plan5_P4A_TR1.
