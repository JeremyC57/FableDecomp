# Agent BEH10 (2026-12-06): the behaviour lane after BEH9 (worktree wt_BEH10 = HEAD 77f31d56a1)
Tools: BEH9's tools/ copied (paths -> agentBEH10 / wt_BEH10). q41.txt = the 41 open PRIORITY beh8 lines + 0x00A36F70.

## Evidence
- FableWin.pdb (repacked 4k, llvm-pdbutil dump -symbols; scratch/FW_PROC_FLAGS.txt): `CThing::Alloc` S_FRAMEPROC flags `has eh | marked inline`;
  `CThing::operator new` flags empty (NOT marked inline); `CClassFactory::CanAllocateClassInfo` flags empty. Both CThing procs in Mod 0373
  `debug\thing.obj`. By b3 ruling 2: operator new not inline -> unit form, owner 0x004C7380. (Alloc itself is marked inline: reported, does not change the form.)

## T3 / locks screen of the 42 rows (T3_PORT_QUEUE columns address / unit)
- Own-port T3 lines (address column = the row; the respell IS the port; release tags nf319 nf320 nf321 nf322 nF325 nf324):
  008fd860 (nf320/322/nF325), 00917110 (nf324), 008fdb67 (nf324), 00934100 (nf319/321: PDB bool DIFFERs), 009340f0 (nf324), 008ff9a0 (nf319/322/nF325),
  009425e0 (nf324), 0091e480 (nf319/322/nF325), 00902134 (nf324).
- 0093d720: nf290 names it in the UNIT column of 0x008FCFF0 (another row's port).
- No T3: 00917ad0 009174d0 009429c0 00946670 00954b50(nf437 family only) 0095b280 0096c870 00962b80 0096cb20 00970610 00934920(nf311 other) + ??_G/??1 + 008fe95b + 00a36f70.
- nflocks: 13 of the rows have owner `released` (fine).

## Tools (new): mkrun.sh (run skeleton + head payload), newpay.py, gradeRunNew.sh (waits on LANDING_IN_PROGRESS), mkres.py (RESULTS / SELF_SYMBOLS),
## symsec.py (one symbol's section sha + relocations: use it, NOT fdiff.sh, to prove a leaf equal), trksim.sh (shadow worktree + naming_status
## --dump-rec -> status moves), holds.py (land_check's per-row holds against the repo), vfs.py (retail vftable slots + landed self names).
## rsone.sh: OLD= / RENX= env; clc.sh clang pre-check now passes -Wno-error=address-of-temporary (HEAD rows use &Temp()).
## Recipe: an alias `_Methods` struct's inline helpers -> an access struct deriving from the real header class (no data, no virtuals) and
## static_cast<Access*>(this)->helper(): keeps the inline structure, so the leaf bytes stay HEAD's (a free inline with a brain parameter changed
## the CAnimFilter vptr-store scheduling in 0x00970610 and the register choice in 0x0095B280).
## Slip: rsA's first vland grade ran while LANDING_IN_PROGRESS (DEF7) existed (my check echoed instead of waiting); regraded after; gradeRunNew.sh waits.

## Run rsA (11, ready): see runs/rsA/README.md. Header first: CAIStateGroup_VersusEnemyBase.h (_ONREPLACE).
## Run rsB (5, ready, --release-t3 nf324): runs/rsB/README.md. Header first: CAIStateGroup_MinionKidGroupTag.h (_ONREPLACE).
## Held: 0x00934920 (RN-W2B-1 leaf-referenced NEQ copies identical in HEAD; held_src/00934920.cpp). Not done: 0x00954B50 (Teleport; MazeBase quarantine).

## Run rsT (3, ready): 0x00A36F70 -> ?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z + binders 0x004C7380 / 0x004CA1D0 (RENAME_MAP), table replace, relabel.tsv.
## Run u1 (1) + batch b1 (1): CThing::Alloc 0x004CD4D0 by the unit form (owner 0x004C7380 holds the Alloc body; b1 = thin row). Order: rsT, CThing.h
##   (FABLE_RETAIL_CTHING_CLASSTYPE_CTOR), u1, b1. b1 graded on a shadow root (tools/mkshadow.py; rebuild/include must be a real dir in the shadow
##   so `../src/compiled` resolves inside it: replace a header there too).
## HEADER_REQUESTS: CClassFactory.h CanAllocateClassInfo opt-in. NAME_FIXES: 0x004C9030 QAE -> IAE, 0x00917AF0 InitStateGroup signature.

## Run rsG (5, ready): ??_G thin rows (NF474 form) over the landed Alloc rows; 11 others held (HELD.tsv: ??1 prerequisites, ruling 9, DIFFER).
## b2 (BEST AFTER Allocs from BEH7 drafts) dropped: RELOC_CONFLICT on intermediate base ctors (Cover x3, LightWorkCandle, SitOnSeat / SitOutside) and
##   ruling 9 BAD (HoverHornetQueenTakeDamage). They need the BEH8 intermediate-base recipe; their slot names are bound once rsA / rsB land.

## Landing order (hand-back)
1. header CAIStateGroup_VersusEnemyBase.h -> runs/rsA (11)
2. header CAIStateGroup_MinionKidGroupTag.h -> runs/rsB (5, `--release-t3 nf324`)
3. runs/rsT (3; + relabel.tsv, table replace)
4. header CThing.h (FABLE_RETAIL_CTHING_CLASSTYPE_CTOR) -> runs/u1 (owner; regenerate head/payload after rsT) -> batches/b1 (0x004CD4D0 thin row)
5. runs/rsG (5) -- independent of 1-4
Overlay: HEADERS/engine/{CAIStateGroup_VersusEnemyBase,CAIStateGroup_MinionKidGroupTag,CThing}.h, hdrcheck_latest.txt all =same; each run carries its copy.
## Lock slip (full): besides rsA's first vland grade, several single-row cl compiles (rsone.sh / clc.sh objsec checks for rsA, rsB) ran while
##   LANDING_IN_PROGRESS (DEF7) existed. All gating grades were rerun after the lock cleared; gradeRunNew.sh now waits on the lock.
## Follow-up: 0x004CA1D0 CThing::Create also inlines operator new through a local CThing; by the same FableWin evidence it belongs in the Thing.cpp unit.
## RULINGS_NEEDED 1-7. Each run carries logs/vland_new.log (the lvw_ grade dirs are deleted).
