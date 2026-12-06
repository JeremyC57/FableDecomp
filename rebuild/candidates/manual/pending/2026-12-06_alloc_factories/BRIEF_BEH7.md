# Agent BEH7 (2026-12-06): the behaviour lane after BEH6, with R1 ruled

You replace agent BEH6 (context ran out; its wife + gdtor runs and b1 landed, commit 698a071f5a = your worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH5.md`, `BRIEF_BEH6.md` (this folder; `<YOU>` = `BEH7`). Workspace `$S/w23/agentBEH7` (write only
   there); worktree `$S/w23/wt_BEH7` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. **`README.md` here, section "R1 ruled"** (owner, 2026-12-06: "do them the way retail does if possible").
3. Read-only, copy what you use: `$S/w23/agentBEH6/` (NOTES.md, runs/pca, tools incl. callers.py / vtslots_obj.py), `$S/w23/agentBEH/` (NOTES:
   the inline-ctor DIFFERs of the first pilot; R1 data), and the other BEH agents' NOTES and tools.
4. The landed records `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` (rulings; BEH6's: `2026-12-06_landing_beh6_wife/README.md`;
   R1 data: `2026-12-06_landing_beh2/R1_CTOR_FLAGS.tsv`, all 311 BEH classes, Ego_r + FableWin agree on each).

## Rules you inherit
- **R1:** where both PDBs mark the default ctor compiler-generated, the class declares no ctor; where retail declares it, declare it with the PDB
  access. An `inline` Alloc models the inlined ctor through the shared header's members (base ctor call, vtable store, member stores in retail
  order). If the implicit form cannot reproduce the bytes after two honest attempts, hold the row with the diff ("if possible").
- **NF532-4:** a gained NEQ pick-any copy at a table address holds a row unless it is byte-identical, relocations included, to one a landed object
  already carries (prove it by hashing both COMDATs). **RN-W2B-1:** a leaf-referenced NEQ copy holds a row even when HEAD has it.
  R-WFB1-AMBIG: an equal-length EQ_AMBIG copy is an EQ read.
- Table verbs `add` / `delete` / `replace` / `rewitness`; lines witnessed outside a run go in HAND_TABLE_CHANGES.tsv.
- Header sets: CCreatureAction*.h, CCombatAction*.h, CAIStateGroup*.h, CTCWife.h, CThing*.h (not *Def.h), the script headers, CIntelligentPointer.h.
  DEF4 runs at the same time (def headers, CWorld / CPlayer / CTCInventory* / NUISystem_*.h, CGameEventDataPackage.h, CCategory.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **R1-released `inline` Allocs:** the CAIStateGroup rows of POOL_BEH.tsv with shape `inline` (about 109), the 7 CThing-family Allocs and
   0x0052AD00 CThingMarker::Alloc, in the implicit-ctor form. Smallest first, batches of about 15; the first batch is a pilot of 5.
2. **pca (0x008B7F80) + T3 nf297's binders** (0x009091D0, 0x009092C0, 0x009093F0 and any other caller under another spelling: `tools/callers.py`)
   as one run, so 0x008B7F80 ends with one spelling and nf297 can be pulled; then BackAwayUpdate 0x00986830 BEST AFTER it.
3. HeroTitleAtHero / ToSelf IsRunnable 0x009856C0 / 0x00985890, MarriageCommentUpdate 0x00985A60 (callees in BEH6 NOTES).
4. Nested entity-script Allocs in-class (CHTG_Audience after the 0x00D72160 ctor port onto engine/CQ_HangingTreeGoodScript.h; CHTG_Executioner;
   the forward-declared ones), then the ~50 level-script members in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD; hdrcheck2 `=same` (or an includer regrade
where it is vacuous). land_check pre run by you; no git; write only under `$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS`
exists. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
