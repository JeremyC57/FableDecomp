# Agent DEF32 (2026-12-07): the def lane after DEF31 (worktree wt_DEF32)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/gf | scope 1, one unit: 0x013B8AA8 = Ego_d `?GForceProcessing@CMenuEntry@NUISystem@@1_NA` (protected static). Respell CManager::Action 0x0041E6D3 and CMenuEntry::ProcessEvent 0x0053D200 (one #define each); NUISystem_CMenuEntry.h add-only `FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING` + the sanctioned removal of the unused `extern double g_MenuTimer;` | **READY** (0x0053D200 strict RM PASS; 0x0041E6D3 non-strict RM PASS, strict HEADER_POLICY as HEAD; warnings / pk / relsym / vtgate2 identical to HEAD; 52 landed includers object-compared before/after: all identical; 1 move; land_check pre PASS after the claim check) |
| runs/he | scope 2, one unit: ctor 0x006D7170, implicit ~CTCHeroExperience 0x006DB7E0, ~_List_base<pair<EDamageAttribute,long> > 0x006DA9A0, all full ports; CTCHeroExperience.h add-only `_MEMBER_TYPES` + `_CTOR_IMPLICIT_DTOR`; relabel 0x006DA9A0 | **READY pending R32-2 + R32-3** (strict RM PASS x3; relsym 0; 93 includers + 11 tests preprocess identical; pk: 5 gained pick-any STLport copies per TU row, one leaf-referenced; vtgate2 BAD only on 3 landed made-up slot selves; 3 derived slot lines kept (no move); 2 moves; land_check pre PASS after the claim check) |
| held | campaign runs 4-5, the 3 CTCHeroExperience slot owners, CWorld rows | HELD.tsv |

## Landing order
gf and he share no row, header or table line (independent; either order). Each EXPECTED_MOVES is measured alone against the worktree
(gf: 0x013B8AA8 -> agree_pdb; he: 0x0053C965, 0x006DA9A0 -> agree_std). Both stop at the claim check (the coordinator adds the DEF32
claim line). Catalog flags, no FLAGS.tsv. No HAND_TABLE_CHANGES (every table line is witnessed by a row of its own run). he carries
relabel.tsv (0x006DA9A0). If R32-2 is refused, he is held whole (the dtor row cannot be emitted without the ctor TU; 0x006DA9A0 alone could
land, but its move then needs the CAttackHistoryList delete, witnessed by 0x006DB7E0).
Headers: gf engine/NUISystem_CMenuEntry.h (DEF set), he engine/CTCHeroExperience.h (granted); BRIEF_BEH38's set names neither. CWorld.h
untouched.

## Findings
- GForceProcessing: every non-member store goes through the inline public GSetForceProcessing (FableWin), so the protected static compiles
  in CManager::Action; only 0x0041E6D3 / 0x0053D200 emit any GForceProcessing symbol among the 52 includers. The old public declaration stays
  behind `#ifndef` (add-only); R32-1 asks to drop it.
- Removing a declaration renumbers MSVC's local `$L` labels (0x0053D200's HEAD object: `$L9076/$L9078` v `$L9439/$L9440`), so objeq.sh
  reports SYMS_DIFF on a code-identical object; normalise `$L\d+` before calling it a difference.
- clang's syntax gate fails some landed rows on CWideString (fable_string.h:495/497, `unsigned short[]` literals); for object compares of
  landed rows use cl directly (gen/cl1ng.sh).
- ~CTCHeroExperience is `compiler-generated` in both PDBs' type records (LF_ONEMETHOD attrs; llvm-pdbutil cannot open the raw PDBs
  ("Too many directory blocks"), use the repacked dumps `$S/w23/agentBEH/pdbq/{Ego_r,FableWin}_types.txt`). A user-declared empty dtor on
  the shared class gives retail's 51 instructions plus a vtable store; the implicit one (emitted by the ctor's TU) gives exactly retail's.
  The ctor 0x006D7170 then compiles to retail on the shared STLport (vector(n), list()) and FableWin GetPHeroStatsDef with no extra opt-in.
- hdrcheck2 is vacuous for CTCHeroExperience.h (each macro alone leaves the generated branch); the includer preprocess compare is the proof.
- CGameDefinitionManager.h with DEFPOINTERS needs FABLE_RETAIL_CRESOURCELIST + FABLE_RETAIL_CDEFINITIONMANAGER (sizeof 0xE0 assert) and
  CCharString first (engine/CHeroStatsDef.h does it), as the landed 0x0057A939.

## Process disclosures
No git (the no-op shim on PATH only for gen/trk.py; land_check ran without it). Wrote only under $A. Background jobs were mine (waited on by
PID); none left running. The coordinator landed during the session (LANDING_IN_PROGRESS seen once; my probe compile waited); afterwards the
repo's copies of every header and row source the runs touch were checked equal to the worktree's. Context ran out before scope 3.
