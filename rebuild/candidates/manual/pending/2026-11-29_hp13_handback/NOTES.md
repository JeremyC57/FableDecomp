# HP13 (2026-11-29): CCombatSequenceDef header + 13 rows, two MiniMap units, 0x0082CD00, the CELR definers; items 3 and 4 blocked

## Setup
- work/inc_head, work/inc_new: copies of rebuild/include (inc_head equal to the repo at start and at hand-back); work/root_{head,new}:
  symlinked repo roots with rebuild/include, rebuild/build and work/ in this folder; work/root_gen: the gen_class_headers sandbox
  (tools/decomp_pipeline copied, rebuild/include a real copy, the rest symlinked); work/root_ctl: planted-control tree. Every compile ran
  with FABLE_ROOT / ROOTDIR = a sandbox root and LANDVERIFY_WORK in this folder.
- Tools: HP12's copied (agentHP12 -> agentHP13, lock screens -> HP13). New: hpscan.py (static r449d scan HEAD v new tree for every row
  matching a regex), port_csd.py, objeq.sh (whole-object HEAD v new: symbol names + every non-debug section incl. .drectve, no bytes
  printed), gradepair.sh / gradepair0.sh; trk_sandbox.py gains `catalog` (CATALOG.tsv auto-re names applied before the compare).

## Headers (HEADERS/, HEADERS.diff)
1. engine/CCombatSequenceDef.h (new): gen_class_headers.py --classes CCombatSequenceDef in the sandbox (it now reconciles clean: retail
   size 0x68 = GetSizeofClass 104, so it writes engine/ instead of _quarantine/), plus a hand-added retail branch
   FABLE_RETAIL_CCOMBATSEQUENCEDEF (RHP9-7; CKickableDef.h form): `: public CParentDefClassBase`, the 0x004588A5 class body (Alloc, ctor,
   Transfer / Copy / GetSizeofClass, out-of-line operator=, Ego_r members at retail offsets, enums forward-declared), one pinned size
   assert. It needs FABLE_RETAIL_DEF_CLASS_BASE from the includer (not defined inside). Every declared member's mangled name is in a PDB
   set (GetSizeofClass FableWin only; the rest both). The generated flat text is the default branch.
   The generator also rewrote INDEX.tsv's line (QUARANTINED -> OK) and removed engine/_quarantine/CCombatSequenceDef.h (no includer: closure
   0); RECONCILE.tsv keeps its stale SIZE_CONFLICT line (the generator did not rewrite it).
2. engine/CDrawMiniMap.h: add-only FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP13_DECLS in the retail CLASS branch (IsFinishedOpening /
   IsFinishedClosing / IsActive / GetRingAlpha const, ToggleCentering; each spelled in both PDB sets). The block moved the unpinned
   `FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawMiniMap) == 0x160)` of the TYPED_PASS26 branch from line 149 to 159: pinned
   `FABLE_STATIC_ASSERT_AT(149, ...)` (same typedef name).
3. engine/CPlayerGui.h: add-only FABLE_RETAIL_CPLAYERGUI_HP13_DECLS (IsMiniMapActive, GetMiniMapRingAlpha const; both sets). No
   unpinned assert below it.
- equiv_check (copy v copy, S in this folder): closure of the two CCombatSequenceDef files 0 rows (hclosure), so nothing can flag; the
  control token in engine/CCombatSequenceBase.h flags 172 of its 182-row superset closure (the 10 others reach it only through branches
  they do not define: evidence/equiv/csb_noflag.txt). CDrawMiniMap.h + CPlayerGui.h: closure 200 rows; planted tokens flag 200 of 200;
  the real trees inc_head v inc_new: 0 rows differ (evidence/equiv/).

## Item 1: CCombatSequenceDef (RHP12-2)
- Static scan of every row naming the class (evidence/i1/strict_scan.tsv): 3 FLIP (strict PASS at HEAD, HEADER_POLICY with the header
  unported: 0x004588A5, 0x004588C2, 0x00461D4B), 8 MORE (already HEADER_POLICY, +1 warning). All 3 FLIP rows and 3 MORE rows
  (0x008B07E0 / 0x008B0830 / 0x008B0870) are ported: each object is identical to HEAD (objeq), so unit hp13_csd_header is six text
  ports that change no byte or symbol. 0x008B0B60 ported the same way but holds (R502-2, HOLDS.tsv, RQ HP13-2). The other four MORE rows
  are not ported (DEBT.tsv, RQ HP13-1).
- CCombatSequenceGeneric's 7 (unit hp13_ccsg, one unit per row): all onto engine/CCombatSequenceGeneric.h retail + HP11's _VIRTUALS,
  engine/CCombatSequenceBase.h retail and the new header: 7 of 7 MATCH / RELOCATION_MATCH, leaves raw-equal, strict PASS (2 rows
  HEADER_POLICY -> PASS), 7 rtti_identified -> agree_pdb. 0x008B06B0's "base model with the action vector" is engine/CCombatSequenceBase.h's
  retail branch (its std::vector<CCombatAction> CombatActions); the body reads only the def's ActionList, so no local base model is needed.
- Definer link (RHP8-6): the 13 landed namers of CCombatSequenceGeneric (compile-only census at HEAD) + HEAD v new unit objects: 0
  duplicates added; planted 0x008B0660 copy, stated before the run as 1 strong external definition, gave exactly +1 (evidence/i1/link).

## Item 2: MiniMap (RHP12-3)
- Two units, each the self respell with its CPlayerGui forward (the forwards were flat stand-ins binding ?Run_<addr>@Sub, so no other
  binder of the old self spellings exists: reloc_bindings has none; R489-1): hp13_minimap_a (0x00644179 + 0x00437830), hp13_minimap_b
  (0x00643E52 + 0x00437880). All four RELOCATION_MATCH, leaves raw-equal; 0x00643E52 strict HEADER_POLICY -> PASS. Definer link: namers
  0x004A3740 / 0x00643E09 / 0x006441BE / 0x0064499C / 0x0064CA15 + the unit: HEAD's ?Run@T@@QAEXXZ duplicate goes, planted +1 as stated.
- The 13-row re-pilot was not run to a measured stop: 2 of 13 graded and landed (with the 2 selves); the other 11 were not attempted
  (context). 0x004374F0, 0x00437840 and 0x004378D0 need no further header text and use the 0x00437830 template; 0x00437860 has its self and
  callee declared but its callee 0x00643E09 has no self line. Updated sub-shapes: evidence/ITEM2_SUBSHAPES.tsv.

## Item 3 / item 4: blocked (HOLDS.tsv). 0x004C7E50's self is already the PDB spelling; the split is the binders' local CThing models.

## Item 5
- 0x0082CD00 -> CSurface (RHP12-1 condition met by the Ego_r CMinimapData layout). The tracker reads 0x009F2E70's self from its landed
  Leaf line (??4CSurface@@QAEAAV0@ABV0@@Z already; spellings at HEAD: that + the SMember10_14 stand-in, 2), so the dry run shows it
  agree_pdb; but its object still defines ??4CSurface_Methods (self_symbols, unchanged in the repo at hand-back) until HP12's
  hp12_csurface lands. So hp13_small_0082cd00 lands with or after hp12_csurface (else its new ??4CSurface call has no definition at link,
  the gap 0x009BF160's call already has at HEAD). The twins' REMOVE lines give +2 (final_desc).
- CELR `_VIRTUALS` on both definers: no code byte changes, 5 slot targets turn retail, 13 of 13 slots retail. hp13_small_celr depends
  on HP12's hp12_celr_render (slot 4 binds ?Render@CEngineLandscapeRenderer@@UAEXABVCEngineComponentRenderParams@@@Z, the self that unit
  gives 0x00B6B0B0; at HEAD the row still defines the QAE stand-in spelling): land it after.
- 0x00B676A0: SELF_SYMBOLS_ADD.tsv (graded RELOCATION_MATCH PASS at HEAD with its landed Leaf, both PDB sets).

## Tracker (evidence/tracker/, baseline and dry runs back to back from the same HEAD)
- final.tsv (units + the CATALOG line): 12 addresses -> agree_pdb (0x00437830, 0x00437880, 0x00643E52, 0x00644179, 0x008B0660 / 70 / 80 /
  90 / 6B0 / 6E0 / 700, 0x009F2E70); final_desc.tsv (+ the two REMOVE lines): 14 (+0x009F2E40, 0x009F2E50). 0 NEW_SPLIT in every run.
  Without the CATALOG line 0x00437830 reads catalog_standin (nocat.tsv). agree_pdb 31,861 -> 31,875.

## For the coordinator
1. Land HEADERS/ (4 files + the _quarantine removal, HEADERS.diff), then UNITS/hp13_csd, hp13_ccsg, hp13_minimap, hp13_small (each run
   dir: rows/, orig/ checked equal to HEAD, head/payload.json, rows.txt, UNITS.tsv, SELF_SYMBOLS.tsv, RESULTS.tsv; no tests change).
   hp13_csd and hp13_ccsg need engine/CCombatSequenceDef.h; hp13_minimap needs the CDrawMiniMap.h / CPlayerGui.h blocks.
2. TABLE_CHANGES.tsv (1 delete, 2 adds), CATALOG.tsv (4 lines, before the tracker compare), DESCRIPTIVE.tsv (2 REMOVE, with
   hp13_small_0082cd00), SELF_SYMBOLS_ADD.tsv (0x00B676A0), T3_CLOSED.tsv (nf303's 0x009F2E70 line closes, R504-3).
3. Order: hp12_csurface before (or with) hp13_small_0082cd00; hp12_celr_render before hp13_small_celr.
4. Census objects read (RHP8-6 / R493 note): no compiled namer binds an old spelling of the four item 2 selves or of the CCSG stand-in selves
   (objdump -t of work/census_i1 / census_i2); the include tree declares none of the MiniMap members' old signatures (R491-1); no gained
   pick-any symbol is another row's self. apply_table --dry on a sandbox: 3 lines, 0 misses, no new multi-target (evidence/gates/).
   pin_asserts over the two edited headers: 0 more pins (the hand pin in CDrawMiniMap.h is the one it would make). The generator keeps the
   new header on a rerun (its RETAIL_MARK matches FABLE_RETAIL_).

## Departures (recorded)
- The item 1 definer link ran in the foreground (nohup without &), once; the item 2 link ran in the background.
- 0x00B676A0 was graded at HEAD without a lock (a HEAD-only compile of an unchanged landed row, like a census).
- 0x008B0B60 was locked and graded, then released (held).
