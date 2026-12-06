# Agent BEH13 (2026-12-06): behaviour lane after BEH12 (worktree wt_BEH13 = HEAD 6ce1e4cc15)
Tools: BEH12's tools/ copied (paths -> agentBEH13 / wt_BEH13, oracle tag BEH13_). New: tools/revinc.py (transitive includers of a header),
tools/pp1.sh (one-file preprocess compare), tools/land_check_noclaim.py (local copy of land_check.py with ONLY the claim test skipped, to prove
every other pre stage; the coordinator runs the real one).

## Item 1: the CThing unit
### run rsU (2 rows) + batch b1 (1 new row): READY
- Owner 0x004C7380 (operator new) gains CThing::Create's body and emits the in-class CThing::Alloc (nf88 address helper, scaffolding).
- 0x004CA1D0 Create: port of its row-local CThing model (R522-7 port): now a thin Option S row including the owner.
- 0x004CD4D0 Alloc (b1, NEW): thin Option S row including the owner. The ONE in-class attempt matched first time (cmp: Alloc EQ 47,
  Create EQ 95, ??2 EQ 34), so the unit form is the in-class form (ruling beh10_rsA 2 / AUTH30 R2).
- engine/CThing.h (overlay, add-only): FABLE_RETAIL_CTHING_ALLOC_INCLASS (wraps the existing Alloc declaration line in #ifdef/#else: body
  `{ return new (false) CThing(15); }` vs the old declaration), FABLE_RETAIL_CTHING_CLASSTYPE_CTOR (protected CThing(unsigned long), BEH10's
  text), FABLE_RETAIL_CTHING_CREATE (public static Create). New macros used nowhere else in the tree (grep).
- Gates: vland strict headers + strict leaf: 3 x RELOCATION_MATCH PASS, 0 WARN. pk_all: 0 NEQ (owner / Create: EQ=2 NOADDR=2; Alloc: ??2 EQ
  0x004C7380, Create EQ 0x004CA1D0; NOADDR = GetPCurrentThingManager pick-any + the anonymous helper). No ??_7 emitted (vtgate2 n/a).
  Relocations: ??0CThing@@IAE@K@Z (bound 0x004C9030), ?ConstructFromParams@CThing@@IAE_NJJJ_N@Z (0x004CA010), CanAllocateClassInfo
  (0x00A36F70), PCurrentThingManager (0x013B8A1C), all already bound. hdrcheck2: CThing.h CHANGED default=same, all 82 macros =same.
  Link (LINK= cleared, /FORCE:UNRESOLVED): owner object + HEAD InitThingTypes 0x00522A20 object: ?Alloc@CThing resolved by the owner's
  COMDAT, no LNK2005. land_check pre (local copy without the claim test): screen / holds (no T3, lock or claim) / results / stale: PASS.
- Preprocess compare over CThing.h's transitive landed includers (tools/revinc.py: 87 headers, 5,005 sources): see pp/rsU_cthing.txt.
  The only DIFF kind seen is __FILE__ inside a GFAssert at CThing.h line 58 (the overlay path string; same line number), not a change.
- Tracker: no move for 0x004C7380 / 0x004CA1D0 (selves unchanged); 0x004CD4D0 becomes landed under its PDB spelling (b1).
- UNITS.tsv in the run: 0x004CA1D0 and 0x004CD4D0 are Option S members of unit 0x004C7380.
### rsC 0x004C9030 (ctor, access) + binders 0x005296B0 / 0x008385B0: HELD (not started, by the probe)
- Probe probe/vt.cpp (not a row): ??_7CThing emitted from engine/CThing.h (_ORIGINAL_VTABLE + _DTOR + _CLASSTYPE_CTOR): vtgate2 GATE2 BAD:
  slot 2 0x004C9120 (model lacks CThing's own Save override: emits ?Save@CClass, binding ?Save@CThing@@UAEXAAVCCharString@@@Z),
  slots 3 / 15 / 18 / 36 / 41 / 43 / 44 bound to landed made-up or QAE spellings (?SerialiseGameState@CThing@@QAE_NH@Z, ?CreateFromDef@CThing@@
  QAEXPBUCThingDef@@@Z, ?ValidateThing@CThing@@QAE_NJ@Z, ?DrawPreparePrimitivesForRendering@CThing@@QAE_NPAUCRenderContext@@@Z,
  ?OnCollision@CThing@@QAEXJJJPAV1@@Z, ?OnLevelUnload@CThing@@QAEXXZ, ?IsFrameUpdated@CThing@@QAE_NXZ), and RETAIL_LONGER (retail 0x01239ABC
  has more than the model's 46 slots). The port also needs a CClass(CClassFactory&, unsigned long, bool) 0x00A372D0 declaration in
  engine/CClass.h (outside the BEH set: HEADER_REQUESTS.tsv). The global 0x013B8A20 (g_thingCount: ctor ++, dtor 0x004C8310 --) is
  Ego_d ?NoThings@CThing@@2JA by usage (NAME_FIXES.tsv, one PDB, no address in the set).
- T3: 0x005296B0 is named by nf374 (T3_PORT_QUEUE col 2; its port line is the binder 0x005299C0's CThing::CThing(long) model) and 0x008385B0
  by the nf437 family line; neither closes in a respell of the ctor call.
## Item 2: 0x00917050 / 0x009170B0 via binder 0x00917130: HELD (T3)
- 0x00917130 is named by T3 nf290 (stand-in vector by value, CThing* for const CThing*) and nf386 (the real STLport vector instance). Its
  GetPLogPile / GetPBonfire respell is a port onto CAIStateGroup_ThrowLogsOnFire.h, but the row also carries a 139-line local model
  (vector<T>, CThingCreature, CAIBrain, CAIStateGroup_MoveGoodsBase); the run must be that T3 port and close nf290 / nf386. Not attempted.
## Item 3: thin ??_G rows (READY)
- run rsG: 0x008FFF58 CleanWork / 0x008FFF18 CleanHouse ??_G, thin rows on the landed BEH12 Allocs (README there).
- run rsW: MinionSitAtWork: new header engine/CAIStateGroup_MinionSitAtWork.h, ctor 0x008FF28D ported (the "short landed ctor vftable" fixed),
  Alloc 0x0090215C repointed, 0x008FF29F ??_G thin row on the ctor TU (README there). Finding: an R1 implicit ctor's out-of-line COMDAT can be
  emitted with a placement-new constructing helper in a /Os TU (EQ 18 with or without #pragma inline_depth(0); the row uses none).

## Landing order (all independent of each other except b1 after rsU)
1. rsU: HEADERS/engine/CThing.h (add-only: _ALLOC_INCLASS, _CLASSTYPE_CTOR, _CREATE) -> run (2 rows, UNITS.tsv) -> batches/b1 (0x004CD4D0, new
   thin row; needs rsU's owner source in the tree).
2. rsG: relabel.tsv -> run (2 rows).
3. rsW (ON RULING 3: the constructing helper): HEADERS/engine/CAIStateGroup_MinionSitAtWork.h (NEW) -> relabel.tsv -> run (3 rows).
Each run: land_check pre PASS through every stage but the claim test (local copy tools/land_check_noclaim.py; the real call stops at the claim
because no COORDINATION_CLAIMS line starts with BEH13). Grade dirs, shadows and the tracker dump were deleted after recording (disk).
## Held / not reached
- rsC 0x004C9030 + QAE binders 0x005296B0 / 0x008385B0: RULINGS_NEEDED 1, HEADER_REQUESTS (CClass.h ctor), NAME_FIXES (NoThings).
- Item 2 (0x00917050 / 0x009170B0 / binder 0x00917130): T3 nf290 / nf386, RULINGS_NEEDED 2.
- Item 4 (0x00970610 / 0x0095B280 ports, Cover / HoverHornetQueen Allocs, 0x00934920, CThingMarker, JackOfBladesStage3, BackAway / HeroTitle /
  Marriage, the GameMaster / SitOutside T3 ports): not attempted (context).
- Follow-up census: 0x0090F770 / 0x0090FBF0 still declare CAIStateGroup_MinionSitAtWork locally (port onto the new header).
