# Agent BEH7 (2026-12-06): the behaviour lane after BEH6, R1 ruled (worktree wt_BEH7, HEAD 698a071f5a)

Tools: BEH6's `tools/` copied (paths -> agentBEH7 / wt_BEH7, oracle tag BEH7_). New:
- `isurvey.py` (-> `isurvey.tsv`): the 109 unlanded `inline` CAIStateGroup Allocs: push size, base-ctor target, vftable.
- `mkinl.py <batch> <addr>...`: header rows. Takes the preamble of a landed includer, requires the preprocessed class to declare 0 ctors and 1
  Alloc, clang-checks, then minimises the preamble (a line goes only if the class, its direct base, CAIStateGroupBase and CBaseClass stay
  textually identical; the CAIStateGroupBase macros and `EXTRA_DEFS` are kept). Writes the row, test and spec (col 5 = ??2;??0<Base>;??_7<C>, col 6 = vftable).
- `mknohdr_inl.py`: no-header rows on engine/CAIStateGroupBase.h; overrides = the retail vftable slots that differ from the base's 0x01288C60.
- `vtgate.py <obj> <C> <vft>`: every emitted vftable slot = the spelling bound at the retail slot address (self_symbols / reloc_bindings /
  landed `// Leaf:`; an unlanded target needs a PDB-set spelling, NOBIND), slot 0 by bytes (our ??_G<C> COMDAT vs retail), retail not longer.
- `vtdiff.py`, `gname.py` (slot-0 ??_G spelling report -> NAME_FIXES), `r1wrap.py` (the R1_IMPLICIT_CTOR wrapper), `qchk.sh` (fast cl compile:
  leaf EQ + vtgate + leaf relocation targets = spec col 5), `post.sh` (after grade.sh: SELF, PK, VTGATE, PPCHECK with 0 ctor decls).

## Item 1: R1-released `inline` CAIStateGroup Allocs
**R1 form reproduces retail.** No ctor declared + `#pragma optimize("s",on)` + `return new C;`: cl inlines the implicit ctor exactly as retail
(`call <base ctor> ; mov [esi],vftable`), first attempt for every direct-CAIStateGroupBase row with a clean header. /O2 without the pragma
DIFFs (`add esp,4` for retail's `pop ecx`).
**What RELOCATION_MATCH cannot see (the gates added):**
1. The emitted vftable COMDAT: a header missing an override still gives an EQ Alloc but the wrong slot (OnHeroPush slot 11). `vtgate.py`.
2. Intermediate bases: an opaque base layout lets cl inline the base's implicit ctor down to `call CAIStateGroupBase()`: same bytes, wrong
   call target. Only the strict-leaf WARN RELOC_CONFLICT / RELOCSYM show it. Fix: the base header's real-member branch (CIntelligentPointer
   member constructed) so the base ctor stays out of line; its COMDAT then reads pk EQ at the retail address.
3. Gained pick-any copies: ??0<C>, ??1CAIStateGroupBase, ??_G<C> (+ base ctor / CIntelligentPointer copies): all EQ, EQ_AMBIG or NOADDR so far.

| batch | rows | matched | form |
|---|---:|---:|---|
| b1 | 5 | 5 | pilot: header unchanged, direct base |
| b2 | 12 | 12 | header unchanged, direct base |
| b3 | 15 | 15 | no header (mknohdr_inl) |
| b4 | 6 | 6 | 4 no header, OnHeroPush (new ISRUNNABLE opt-in), KidWanderNearKids (NOBIND slot) |
| b5 | 8 | 8 | 4 R1_IMPLICIT_CTOR wrappers, 4 on MazeBase / TrollBase real-member branches (second attempt) |
| b6 | 5 | 5 | new _ALLOC_DECLS opt-ins (EarthTroll also on the TrollBase real branch) |
| b7 | 1 | 1 | MinionReactToAlert (no header; a tool bug had held it) |

52 of the 109 matched, 0 held among graded rows. HELD.tsv (counted): 13 HELD (a landed stand-in at a vftable slot -> NAME_FIXES), 4 NOT_DONE
(the compiled branch lacks overrides, or no class head to anchor an opt-in), 40 NOT_ATTEMPTED (mostly intermediate bases).
The 5 intermediate-base rows (b5 x4, b6 EarthTroll) also emit the base's vftable: gated too (MazeBase 0x0128C1AC, TrollBase 0x0128C008), OK.
Tool fix: vtdiff.nm() now ignores a non-mangled `// Leaf:` text (0x0090F1C0 `Update`) and uses self_symbols.

Held / not done (inline CAIStateGroup): see HELD.tsv.

## Header opt-ins added (overlay $A/HEADERS, 10 headers; hdrcheck2 in batches/b6/hdrcheck_all_overlay.txt: default=same, every pre-existing macro =same)
- `FABLE_RETAIL_CAISTATEGROUP_ONHEROPUSH_ISRUNNABLE` (OnHeroPush.h): public virtual IsRunnable (b4).
- `FABLE_RETAIL_<CLASS>_R1_IMPLICIT_CTOR` (StandStill, MinionKidCalledToMother, SetupWares, MinionWander): `#ifndef` around the compiler-generated
  ctor's existing declaration (lines added only; RULINGS_NEEDED #1) (b5).
- `FABLE_RETAIL_<CLASS>_ALLOC_DECLS` (SeekPerceivedThing, BirdGroundWander, HandyMan, NymphAttack, EarthTroll): public static Alloc (b6).
- FABLE_STATIC_ASSERT lines below an insertion are pinned to their old line (FABLE_STATIC_ASSERT_AT) by the tools.

## Item 2: runs/pca (0x008B7F80 + binders 0x009091D0 / 0x009092C0 / 0x009093F0) -- all gates pass; land_check pre FAIL at holds only
- 0x008B7F80 ends with one spelling (tracker split_fixable -> agree_pdb, the only move). Completes T3 nf297 entry 3 and nf293 entry 26 (0x008BB6F0's
  CRetailString binder): T3_PULL.tsv. Leaves raw-equal, pk 0 NEQ both sides, strict not worse, 3 table `delete` lines. Details: runs/pca/README.md.
- BackAwayUpdate 0x00986830 (BEST AFTER pca): not attempted (context).
## Not reached (context): item 3 (HeroTitleAtHero / ToSelf IsRunnable, MarriageCommentUpdate), item 4 (nested entity-script Allocs, level-script
members), the 7 CThing Allocs + 0x0052AD00 CThingMarker::Alloc (user-declared ctors in both PDBs: declare them with the PDB access).
## Disk / state
All lvw_* grade dirs, the run's lvw / shadow / rec dumps and lc/pca/headwd deleted: re-run `land_check pre` before `post`.
