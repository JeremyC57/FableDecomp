# Agent DEF13 (2026-12-06): the def lane after DEF12 (worktree $S/w23/wt_DEF13, HEAD 3e0ee609b4)

## Status
| run | rows | state |
|---|---|---|
| runs/ctl | 0x00432180 CControlsDef::Alloc PORT (owner) + 0x00430430 ??0 (R1 thin) + 0x00430480 ??_GCControlsDef respell (thin) | READY: RM PASS strict x3, pk 0 NEQ, relsym 0, vtgate 0, tracker = EXPECTED (1), lc pre to claim + lcrest PASS |
| runs/tbdG | 0x00677360 ??_GCThingBaseDef respell (thin of 0x006772D0) | READY: RM PASS strict, pk 0, relsym 0, vtgate 0, tracker = EXPECTED (1), lcrest PASS |
| runs/fe | 0x00431DF0 ??0CFrontEndDef R1 thin row of the Alloc 0x00433080 | READY (RULINGS 5 optional): RM PASS strict, pk = HEAD (ruling 2 pair), no move, lcrest PASS |
| runs/blur | 0x0067C520 owner TU PORT + 0x0067C4D0 (thin, ??1 debt) + 0x0067D610 resize respell (thin) + TABLE_CHANGES delete | READY with RULINGS 1 (one symeq-waived NEQ pick-any): RM PASS strict x3, relsym 0, vtgate 0, census 0 new variant, tracker (TABLE_CHANGES applied) = EXPECTED (2), lcrest PASS |
| runs/orm | 0x00679560 COpinionReactionManagerDef ctor PORT + HEADERS/ (2 add-only opt-ins, granted) | READY with RULINGS 2 (two symeq-waived clear copies, as DEF12): RM PASS strict, hdrcheck2 =same, includers 3+3 0 differ, no move, lcrest PASS |
| runs/d13 | PRIORITY def13 respells 0x00434110 / 0x006314B0 / 0x00631510 | READY: MATCH x2 + RM strict, pk 0, relsym 0, tracker = EXPECTED (3), lcrest PASS |
| runs/stl | 0x00746EB0 ?IsAbleToSneak@CTCStealth@@QBE_NXZ (def11_b1 ruling 4) | READY: RM PASS strict, pk 0, relsym 0, tracker = EXPECTED (1), lcrest PASS |

13 rows, all READY. NF532-4 census for every pick-any name the runs bind or emit anew (evidence/CENSUS*.tsv per run): ??_G / ??0 / ??1 CControlsDef
(8 sources), ??_GCThingBaseDef (196), ??_GCUIDef@NUISystem (88), ??0CFrontEndDef (10), the two CBlurredAttitudesDef resizes (10), the opinion-map _M_erase / clear
(74): every run copy equals every landed copy, except the two waived lines (RULINGS 1, 2). s_unit_check: OK for all five S units (sandbox with every run row). land_check pre stops only at the claim stage on every run (the coordinator adds the DEF13 claim line); gen/lcrest.py ran the rest: PASS x7.
Not run (context): HELD.tsv. No run row is named in T3_PORT_QUEUE.tsv (checked every address); the T3 nf387 line mentions CBlurredAttitudesDef::operator=
copies: runs/blur's TU emits it EQ, but that line is not this run's port.

**Landing order:** ctl (relabel.tsv; owner and thin rows land as one unit: land_scripted copies every run row before grading) -> tbdG (relabel.tsv) -> fe -> blur (TABLE_CHANGES delete,
then the unit) -> orm (HEADERS/ first) -> d13 (relabel.tsv) -> stl (relabel.tsv). Independent otherwise. After ctl + fe, PRIORITY def14
`0x00430430 / 0x00431DF0 (R1 form)` closes; after tbdG + ctl the two def14 ??_G lines close; after blur + orm the def14 blur / orm lines and the PRIORITY def13
`(debt)` line close (every ??1CParentDefClassBase copy in these units = 0x00430300's f476d3e250ae; ??_G = 954b80ceb747); d13 closes the three def13 respells.
Thin rows include the owner by path (`../src/compiled/...`): the runs were graded with FABLE_ROOT = a symlink sandbox (gen/mksbx.py) holding the new owner.
I ran no git command and wrote only under $A.

## Follow-ups found
- The landed ??_GCFrontEndDef row 0x00431E40 (row-local model) emits an 11-insn ??0CFrontEndDef copy (c5335120e514) v retail 0x00431DF0's 20 insns (f71e01d6001a,
  the Alloc 0x00433080 and runs/fe): a pre-existing NEQ pick-any; port 0x00431E40 as an Option S thin row of the Alloc (like runs/d13's ??_GCUIDef) to close it.
- 0x0067D6B0 (NAME_FIXES 1) and the rest of the CBlurredAttitudesDefVector stand-in family (0x0067CB20 / 0x0067CC50 / 0x0067D450 self names).

## What I learned (recipes)
- **R1 thin rows need an owner that emits the implicit COMDAT.** A `new T` of an implicit-ctor class emits ??0T as a COMDAT next to the inline expansion, so an
  Alloc on the shared headers is the owner (CFrontEndDef 0x00433080 already was; CControlsDef's Alloc had to be ported first). Retail 0x00430430 / 0x00431DF0
  have no callers at all (kept COMDATs).
- **def ??_G respells:** an Option S thin row of the landed TU that stores the vptr (ctor or Alloc); check the slot bytes with gen/bytecmp.py on that object first.
- **CBlurredAttitudesDef TU (blur):** the implicit assignment chain decides three pick-any copies at once: IMPLICIT_ASSIGN (PDCB) alone 3 NEQ; + CVECTORMAP_ASSIGN
  + STLP_VECTOR_ASSIGN 1 NEQ (__copy 103 v 194); + CDEFCLASSBASE_IMPLICIT_ASSIGN 1 NEQ (??4CDefClassBase, symeq = 0x0067C7E0's); + CRESOURCE_ASSIGN 3 NEQ (wrong).
- **orm _M_erase:** FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (NF178b) removes the /O2 _M_erase copies a ctor's EH cleanup instantiates; the symbols are bound.
- **Header opt-ins that add lines above a FABLE_STATIC_ASSERT change the typedef name** in every includer: hdrcheck2 still prints =same, only the includer
  preprocess compare (gen/ppinc_all.sh) shows it. Pin with FABLE_STATIC_ASSERT_AT(<old line>, ...).
- **`? false : true` v `!x`** on a bool call result: retail's `sbb al,al ; inc al` comes from the conditional; `!x` gives `sbb eax,eax ; inc eax`.
- Run census per pick-any symbol with gen/census_g.sh <list> <out> <sym>... (scan1.sh, -P 4); prefilter by the class's retail-model define or a local class decl.
- gen/ = DEF12's set retargeted (agentDEF13, wt_DEF13, DEF13_), plus gen/census_orm.sh and gen/lcall.sh (land_check pre + lcrest per run).
