# Agent BEH14 (2026-12-06): behaviour lane after BEH13 (worktree wt_BEH14 = HEAD 4cd9a5c399)
Tools: BEH13's tools/ copied (paths -> agentBEH14 / wt_BEH14, oracle tag BEH14_). New: tools/vtdump.py (retail vftable slots with their
bindings). tools/land_check_noclaim.py = the repo land_check.py with ONLY the claim test skipped (diff: lines 105 / 107).

## Item 1: the CThing vftable model
### Finding: the model is NOT short (vtgate2 RETAIL_LONGER is a false positive)
Retail ??_7CThing 0x01239ABC has 46 slots (0..45). The dword after slot 45 (0x01239B74) is 0x00444E45 = bytes 45 4E 44 00 = "END\0", a
string (7 references to 0x01239B74; the following dwords spell "DefinitionSubType"); 0x00444E45 is mid-instruction in retail. vtgate2's
"next dword is in .text" test reads it as a slot. The ORIGINAL_VTABLE model has exactly 46 slots. RULINGS_NEEDED 1.
### Probe (probe/vt.cpp, not a row): ORIGINAL_VTABLE + _DTOR + _CLASSTYPE_CTOR + the new _ORIGINAL_SAVE
vtgate2 with VTG_EXTRA = probe/intended.tsv (the seven PDB spellings for slots 3 / 15 / 18 / 36 / 41 / 43 / 44): every slot OK (slot 0
??_ECThing bytes EQ 30; slots 31-33 / 37-40 / 42 / 45 unbound but PDB-spelled; 38 / 39 the two GetThingStandingOn overloads in MSVC
reverse order, matching retail 0x004CD260 / 0x004CD250). Only the RETAIL_LONGER "END" line remains.
- Overlay HEADERS/engine/CThing.h: add-only FABLE_RETAIL_CTHING_ORIGINAL_SAVE inside the ORIGINAL_VTABLE branch (Save override,
  ?Save@CThing@@UAEXAAVCCharString@@@Z, Ego_r + FableWin); the macro is defined nowhere in the repo (grep). Not needed by rsV / rsL; it
  goes with rsC. HEADERS/engine/CClass.h: an unmodified copy so far (the ctor opt-in is not written yet).
### run rsV (3 ports, READY): 0x004CD1A0 slot 3, 0x004C7470 slot 18, 0x004C7540 slot 36 (README there)
### run rsL (port + binder rename, READY): 0x004C77D0 slot 43 + binder 0x00833BA0 (README there; RULINGS_NEEDED 2 on rename v port)
### Still to do (not reached / held)
- slot 44 0x004C7BF0 IsFrameUpdated: the port needs the inline IsRenderedThisFrame in CThing.h (retail inlines 0x004C78F0 there; the header
  declares it out of line at line ~723) and CTCGraphicAppearance's long-returning WasRendered / GetUpdatePrimitiveReasons
  (NGraphicAppearance_CTCGraphicAppearance.h, outside the BEH set) and CThingBaseDef::AlwaysFrameUpdate (def lane header, present at line
  36). Binder 0x007040E0 (CThingObject::IsFrameUpdated) binds ?IsFrameUpdated@CThing@@QBE_NXZ: same rename shape as 0x00833BA0 if its
  local CThing has a vptr.
- slot 41 0x004C8DA0 OnCollision (self ?OnCollision@CThing@@QAEXJJJPAV1@@Z) + binder 0x00839080 (binds the QAE ECollideType spelling).
- slot 15 0x004CA930 CreateFromDef: it is a binder named in T3 nf374 (line 0x004CC9B0, binder 0x004CA930); its run must close that line.
- rsC 0x004C9030 + binders 0x005296B0 (T3 nf374) / 0x008385B0 (T3 nf437): held until slots 15 / 41 / 44 are respelt; needs the CClass.h
  ctor opt-in (CClass(CClassFactory&, unsigned long, bool), ??0CClass@@QAE@AAVCClassFactory@@K_N@Z, Ego_r 0x00B76B50 + FableWin) with
  CClass.h's 7 unpinned FABLE_STATIC_ASSERTs pinned; ??_GCThing at 0x004CD3E0 must be byte-EQ (the probe's ??_E is EQ 30).
- 0x013B8A20 ?NoThings@CThing@@2JA: VERIFIED (NAME_FIXES.tsv): Ego_d only (one PDB set), the only @CThing@@2JA in the three sets; the image
  references 0x013B8A20 exactly twice (`inc` in the ctor at 0x004C9110, `dec` in the dtor at 0x004C831C), between the CThing statics
  0x013B8A1C (PCurrentThingManager) and 0x013B8A24 (TCsToBeRemoved). The respell lands with rsC (its binder 0x004C9030).
- Finding: the CClass ctor 0x00A372D0's own landed self is the stand-in ??0CClass_Calls@@QAE@PAUCClassFactory_Calls@@K_N@Z (made-up class);
  reloc_bindings already binds the PDB spelling ??0CClass@@QAE@AAVCClassFactory@@K_N@Z to it (witness 0x00A47110). Its port onto CClass.h
  (with the new _CTOR opt-in) is a follow-up row.

### Headers staged for rsC (staged_rsC_headers/HEADERS; NOT to land alone: no landed row uses them yet)
- engine/CThing.h: FABLE_RETAIL_CTHING_ORIGINAL_SAVE (inside the ORIGINAL_VTABLE branch). Whole diff inside a new #ifdef nothing in the repo
  defines (grep of rebuild/ and tools/).
- engine/CClass.h: FABLE_RETAIL_CCLASS_CTOR (public CClass(CClassFactory&, unsigned long, bool), Ego_r + FableWin) after Save, and the 7
  FABLE_STATIC_ASSERTs pinned at their old lines (FABLE_STATIC_ASSERT_AT) since the opt-in moves them. Proof: transitive preprocess
  compare (tools/revinc.py engine/CClass.h: 5,083 landed sources incl. tests, clang -E -P with / without the overlay holding only CClass.h):
  5,083 SAME, 0 DIFF (pp/cclass_pp.txt.gz, pp/cclass_includers.txt.gz).
- hdrcheck2 over the overlay (pp/hdrcheck2.txt): CClass.h CHANGED and CThing.h CHANGED, default=same and all 87 macro entries =same.
- The rsV / rsL rows preprocess identically with and without this overlay (pp1.sh: 5 x SAME), so their grades hold on the tree headers.

## Landing order
1. rsV (independent). 2. rsL (with its TABLE_CHANGES.tsv). Both: land_check pre PASS through every stage but the claim test.
The staged headers wait for rsC.

## Not reached (context)
Item 1: slot 44 (HEADER_REQUESTS: the appearance query), slot 41 0x004C8DA0 (no-vptr local model with GetInterface templates, the
descriptive 0xA8 callee 0x004CC000 and CThingManager::AddToUpdateList; a full port), slot 15 0x004CA930 (T3 nf374 binder), then rsC and its
binders. Items 2 and 3 of the brief: not attempted.

## Final state (hand-back)
- rsV: READY (3 ports). rsL: READY ON RULING 2 (port + binder rename as one UNITS.tsv unit; if ruled a port, hold the whole run).
- Real land_check pre (lc/rsV.log): screen OK, then FAIL only at "no claim line starts with 'BEH14'"; the local no-claim copy passes every
  stage for both runs (lc/rsV_noclaim.log, lc/rsL_noclaim.log; HEAD grade dirs deleted for disk, REPORT / pk_head files kept).
- No new rows (no batches/); no gained NEQ copy anywhere (NF532-4 / symeq not needed); no ??_7 emitted by any run object.
