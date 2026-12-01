# NF570 notes (2026-12-01, HEAD bf1dcff62c)

Pool: 20 one-binder closure binders. Verdicts (VERDICTS.tsv): ported 14 (one batch, B1, 16 rows), header_lane 1, held 5.
Yield line sent after the first 8 verdicts ("NF570 yield: 6/8, 1, 1").

## B1 (batches/B1, 16 rows, land_scripted run dir)
Rows: 14 pool rows + 0x00814E10 / 0x00814F90 (census emitters of the old GetDummyObjectOrigin spelling, unit 00814d10).
Units: every row its own unit except 00814d10 + 00814e10 + 00814f90 (UNITS.tsv). No thin rows; no shared header is edited; no includer grading
needed (NF549): every change is row-local (row-local declarations / opt-in macros already in the headers).

Gates (all at bf1dcff62c):
- vland: runpair 16/16 RELOCATION_MATCH PASS HEAD and new (evidence/vland_B1{h,n}.log).
- strict (r449d): STRICT_SAME; 15 HEADER_POLICY + 0x00AF7CA0 PASS on both sides; pk_all --leaf on every new object: no leaf-referenced
  NEQ that HEAD lacks (evidence/pk, SUMMARY_v2.txt + SUMMARY_v3.txt).
- objcmp: every leaf RAW_EQUAL + RELOC_OFFSETS_EQUAL; .drectve equal on all 16; ??_7/??_G/??_E/??_R definer sets equal on all 16 (syms/*_diff).
- gained defined symbols (7, work list): ??0CSpawnedFuncAmbush (renamed member-pointer parameter), ?Group@CAIStateGroupTavernKeeperMethods x2,
  ??0CSphere@NBBBMaths@@QAE@MABVC3DVector@@@Z, the new 0x006AC910 self, ??0CFileObject / ??0CPendingObjectSortKey@CThreadedFileManager:
  all NOADDR pick-any leafref n reach n (R524-1) except the self; none is in reloc_bindings; no landed row has one as its Leaf.
- name_gate: new fail set is a subset of HEAD's on every row (counts above in VERDICTS; e.g. 00663f50 27 v 30). Like-for-like notes:
  0x00814D10 / 0x00814E10 / 0x00814F90 print `LOCAL_CLASS CPhysicalPrimitiveSphere` twice (the row's own global model + the bodiless
  NHitLocations::CPhysicalPrimitiveSphere declaration of the callee; engine/NHitLocations_CPhysicalPrimitiveSphere.h pulls the shared
  CThing / STLport, which clash with the row-local CThing): same message text as HEAD's line, total count lower (8 v 9, 8 v 10).
- laymove r3 (repo tool, aeae632ff7): evidence/layout/LAYMOVE.tsv, 31 SAME_OFFSET + 1 DIFF (0x00AF7CA0 CDecal sizeof 0x74 v 0x5C: the
  header's declared NO_CONTAINERS view, no member / sizeof use, landed 0x00AF7C80 form; RULINGS RN570-4). No NO_FIELD / NO_RECORD.
- definer link (RHP8-6): HEAD set 0 duplicates, new set 0; planted control (a copy of the new 0x006AC910 object, stated beforehand in
  evidence/link/EXPECT_link.txt: +1) reads 1 (?Create@CThingPlayerCreature@@...).
- vftable rows (0x00EDC720, 0x0093A080, 0x009C53A0, 0x006E11F0): witness501s slots_obj HEAD v new: VFTABLE_SLOTS_EQUAL (evidence/vtslots.txt).
- callee pairs: differential (evidence/callee/*_diff.txt) and absolute (abs_new.tsv: every new spelling is the target's self or a table
  line; the 20 NOT_BOUND entries are nf.py xr addend artifacts, the same 20 at HEAD).
- old-spelling census (R522-6 / R522-8): 249 landed census objects compiled at HEAD (evidence/census_list.txt, census_B1_vland.log; objects in work/cen_B1, cleared after the scan), llvm-nm for every TABLE_CHANGES old
  spelling + the old 0x006AC910 self (evidence/census_oldsyms.tsv). Remaining emitters: ??ACPendingMap in 0x0098EFF0 (defines + calls:
  HAND rewitness; pk_all --leaf on it: evidence/pk/pk_census_0098eff0.txt, NEQ strong at 0x00991350 as at HEAD, untouched debt of that
  landed row). The CThingSearchTools_Calls and bank-dtor emitters are why 0x007FDB10 / 0x00AF1600 are held; the GetDummyObjectOrigin
  emitters joined the 00814d10 unit. B1's own new objects emit no old spelling (evidence/b1new_oldsyms.tsv). Coverage cross-check: every landed source naming a stand-in token is in
  the census list; the 13 sources naming CThingCreatureBase + WorldUpdate outside it were compiled too (evidence/census_worldupdate.txt):
  none emits ?WorldUpdate@CThingCreatureBase@@QAE_NXZ. New-self census (sources only): only 0x006AC910 defines CThingPlayerCreature::Create
  (0x0089F4A0 / 0x00489D40 call it).
- table: TABLE_CHANGES.tsv 31 lines (18 delete, 12 replace, 1 add), HAND_TABLE_CHANGES.tsv 1 rewitness; apply_table --dry: misses 0,
  multi-target 21 -> 21. Every new spelling is in Ego_r + FableWin (the ??_7 one of the held row aside); the two std::map operator[] are std-scoped.
  The xr rederive's GONE lines for CombatStressTestDebug (?A0x hash) and ??_ECParticleDataBank WBGE are artifacts (kept).
- tracker dry run (tracker/b1v3_diff.txt v base570): 31 split_fixable -> agree_pdb, 0 new splits; 0x00991350 stays split_fixable (2
  spellings) as stated. EXPECTED_MOVES.tsv matches exactly (31).
- T3: T3_PULL.tsv, one entry per T3 line (address = the line's column 2 verbatim; the B1 hits in the note), 98 lines from the all-column
  scan (rows + every relocation target, evidence/t3scan.txt): 27 close (the line's own target is one B1 closes), 71 pull_and_restore. Coordinator's lines: 170 / 1094 / 1095 / 1171 close; 1025 / 1085 / 1123 pull_and_restore (the
  binding of 0x004C9B80 / 0x006A06E0 / 0x009E9F40 is unchanged HEAD = new).

Row-specific:
- 0x006AC910: self respell (SELF_SYMBOLS current_line = old self; relabel.tsv / CATALOG.tsv module). Its test is a standalone copy of the
  old source (vacuous; unchanged, not edited).
- 0x00EDC720 has no self_symbols line at HEAD; SELF_SYMBOLS leaves it out (apply_records would insert one).
- 0x009C53A0 lands 2 of 3 targets: 0x009C4440 IsFileCopyNecessary needs a same-TU body (decl-only screen DIFFER 690v674, evidence/probes/pr_p_4d.log).
- 0x0098F0F0 lands 1 of 2: 0x00991350 stays split (0x0098EFF0's retry-helper stand-in body).
- 0x00AF1600's base rename (CBankFile / CBankSecondaryBase -> CBankFileAsync / CResourceBank) would be like-for-like (R505-2); held (RN570-2).

Stale evidence: batches/B1/evidence/SUMMARY.txt, SUMMARY_v2.txt and table_rederive.txt were written before 0x007FDB10 / 0x00AF1600 /
0x0074C5F0 left B1 and still list them (their row files moved to drafts/held_*); SUMMARY_v3.txt covers the two added rows. The
rederive's lines for the 14 kept rows are unchanged; the two added rows witness no table line.
Rulings: RN570-1..5 (RULINGS_NEEDED.tsv); RN570-4 (CDecal view sizeof) and RN570-5 (rewitness onto 0x0098EFF0) concern B1 rows.

## Not ported
- 0x006DD580 held: T3 nf300 line 522 CPersistTraits FAMILY UNIT; resize needs the vector + self port (nf374 3035). Screen probe passes.
- 0x00717D40 header_lane: F570-1 (screen: only error is the missing default constructor).
- 0x0074C5F0 held: NF531-1 (/alternatename without a shared-header declaration).
- 0x007FDB10 held: RN570-3. 0x00AF1600 held: RN570-2. 0x00F274D0 held: RN570-1.

## Gotcha
- A `#error` in a header makes cl.exe under wine hang for minutes instead of failing (CMusicManager.h without its required opt-ins);
  always clang-precheck a draft (tools/nf.py pre) before a vland compile.
