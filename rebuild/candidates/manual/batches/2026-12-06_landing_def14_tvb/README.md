# Landing DEF14 (2026-12-06): three runs and two new-row batches (6 respells / ports, 3 new rows)

| record | rows | kind |
|---|---|---|
| this (tvb) | 0x0067D6B0 `TransferVectorOfSubComponents<CBlurredAttitudesDef>` off its row-local stand-ins (shared CPersistContext.h body), binding the Ego_r resize spelling at 0x0067D610; owner 0x0067C520 on the new CBlurredAttitudesDef.h `_IMPLICIT_CTOR` opt-in (R1: both PDBs mark the ctor implicit); 0x0067C4D0 comments only; TABLE_CHANGES deletes the made-up `?resize@?@VCBlurredAttitudesDef@@@@QAEXJ@Z` | port |
| `..._feG` | 0x00431E40 `??_GCFrontEndDef@@UAEPAXI@Z` as an Option S thin row of the Alloc 0x00433080 (the NEQ 11-instruction `??0CFrontEndDef` copy is gone); CFrontEndDef.h drops the unused `_CTOR_DECL` block | thin + header clean-up |
| `..._ormG` | 0x0067C3B0 `?GetSizeofClass@COpinionReactionManagerDef@@UAEKXZ` (Ego_r + FableWin; T3 nf324's port, line closed: T3_CLOSED.tsv), 0x0067C570 `??_GCOpinionReactionManagerDef@@UAEPAXI@Z` (Ego_d, one PDB set) thin row of 0x00679560 | respell x2 |
| `..._b1` (new rows) | 0x00404C70 `NUISystem::CIME::ProcessWinMessage` (calls the landed ImeUi rows, reads the bound `gIME`); 0x0062AA70 / 0x0062AB00 `CWorld::EAControlledCreatureStop/StartSneaking` (bind `?IsAbleToSneak@CTCStealth@@QBE_NXZ`), with add-only ctor declarations in CCreatureAction_StopSneaking.h / _StartSneaking.h | new rows |

Coordinator checks: header bases unchanged since the agent's worktree (1a7e028c2c). CBlurredAttitudesDef.h and the two sneaking headers add
only inside new `#ifdef`s, each size assert pinned with `FABLE_STATIC_ASSERT_AT` at its old line; CFrontEndDef.h loses only the unused
`_CTOR_DECL` block (no repo source defines it; the header has no line-based assert). DEF14's includer proofs 4 / 8 / 3 + 4 rows, 0 differ.
land_check pre PASS x3; land 6, 0 held; TABLE_CHANGES delete 1; relabel 0x0067C570. Tracker over the three runs exactly the 3 expected moves
(0x0067D610 split_fixable -> agree_pdb; 0x0067C3B0 / 0x0067C570 rtti_identified -> agree_pdb; agree_pdb 33,477). pk: see rulings 1-2 and
R-WFB1-AMBIG for feG's `??_GCCharString` lines (equal-length EQ at nine addresses); witness OK x3; 3 table lines applied (the 0x0067D610
resize binding, `??1COpinionReactionManagerDef` 0x00678460, `?GetSizeofClass@COpinionReactionManagerDef` 0x0067C3B0; `??_E` skipped).
New rows: strict dry grade RELOCATION_MATCH x3, objcheck9 0 bad, landed strict; reloc_bindings gained 5 lines, each on an address with no
other spelling (the two sneaking ctors, the two ImeUi rows, IsAbleToSneak).

## Rulings on RULINGS_NEEDED.tsv
1. **tvb's `??4CDefClassBase` copy: waived** as `landing_def13_ctl` ruling 1 (the same copy, 9a72e75e50a5, as the landed 0x0067C7E0).
2. **ormG's two `?clear` copies: waived** as `landing_def13_ctl` ruling 2 (the owner 0x00679560's copies, identical to 0x00678460's).
3. **T3 nf324 closed** by hand for 0x0067C3B0: this run is its port and the line names no other row.
4. **CCreatureAction_StopSneaking.h / _StartSneaking.h granted** (add-only ctor declarations; no BEH agent holds them).
5. **The CFrontEndDef.h `_CTOR_DECL` removal is accepted.** hdrcheck2 prints DIFF for the removed macro by design; nothing defines it,
   and the default and every other macro read `=same`, with 8 includers identical.

Not reached / held (HELD.tsv): 0x0062CBB0, 0x0062A180, 0x013B8A98 / 0x013B8AAC, the rest of the R1 follow-up. Follow-up: 0x00679740
COpinionReactionManagerDef::Transfer (T3 nf311 binder) still binds a made-up `?TransferVectorOfSubComponents@CPersistContext@@...`
spelling for 0x0067D6B0 (NAME_FIXES 1), so 0x0067D6B0 stays split_unknown until that port (`PRIORITY def16`).

Worktree HEAD at hand-back 1a7e028c2c; landed on 82ae6fc45c.
