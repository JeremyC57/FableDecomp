# NF544 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF544. Lock owner NF544.
Tools: NF541's tools/, hptools/, hp18tools/, tracker/ copied (agentNF541 -> agentNF544, W501_OWNER NF544). New: tools/screen544.py (item-3
P5a pool + exclusions + landed-includer counts), tools/hdrtest544.py (NF542's hdrtest542.py: NF533-1 by text, class-scoped, full signature,
`--swap` planted control), tools/edits544.py (items 1 / 2 text respells, edits541's mechanism; binder rows keep their Leaf).

## HEAD
- Reading and screen done before "HEAD moved" (text only: no tracker base, no orig/ copy, no lock, no compile). Drafts made through
  symlinks were removed with clean.py; every row was regenerated from orig/ after the move.
- "HEAD moved" (51764edb08, NF541 landed, agree_pdb 32,329). Marker absent. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,329 = the
  coordinator's figure. orig/ copies (sources + tests) taken after the move (work/orig_all). The ref moved once more (17:09, after base1);
  the only tree files newer than base1 are rebuild/COVERAGE.{md,json} and rebuild/manifest/landed_metrics.json (dashboard), so base1
  stands. At hand-back all 42 orig files (sources + tests) are cmp-equal to the tree; no rebuild/include or rebuild/oracles file is newer
  than base1.
- 29 rows locked over the session (LOCKS.txt); 8 released early (not handed back); the 21 run-dir rows released at hand-back.

## Screen
### Item 1 (NF541's unprobed screen passes): 21 rows
- From NF541 evidence/screen/screen_final.tsv: header_test in {declared_new, undeclared, global, p4_declared_new}, minus NF541's 27 run-dir
  rows, its two held probes (0x005DC230, 0x0042E3CE) and the three msvcrt.lib rows: 0x00692380 (P4) + 20 P6 (F541-9 15, F541-10 5).
### Item 3 (P5a below CF): evidence/screen/p5a_pool.tsv, p5a_hdrtest.tsv, p5a_hdrtest_swap.tsv
- Pool: INVENTORY P5a, klass < "CF" (plain string compare): 1,330. Drops (any edit row): inventory t3 352, T3_PORT_QUEUE columns 2 / 3
  (land_check t3_mentions) 348, in_flight 68, NF524..NF543 hand-backs (batches rows, held_rows, LOCKS, FOLLOWUPS, FAMILY_YIELD, ITEM1_YIELD)
  24, HOLDS 5, not open 5, HEADER_QUEUE 5, hold 2 (overlapping): **963 pass**.
- NF533-1 by text (hdrtest544 = hdrtest542): pass_hdr_new 269 (the header declares the PDB spelling), pass_nodecl 651 (no declaration:
  for a port onto the header this is header-lane work unless the member is compiler-emitted, e.g. ??_G), hold_header_old 0, manual 43.
  Planted control (--swap): 249 of 269 flip to hold_header_old, 12 to manual, 8 stay (all eight are nested-class / namespace moves:
  the text test reads the member, not the enclosing scope).
- Re-run after "HEAD moved" (51764edb08): identical pass set (963) and verdicts.
- Empty klass: 437 of the 963 pass rows carry an empty inventory klass (B2 dtor / member rows; '' < 'CF' by the plain compare); 89 of
  them name a header class at or above CF. Without empty-klass rows: 526.
- pass_nodecl split (evidence/screen/p5a_nodecl_split.tsv): 131 member rows with no declaration (header lane), 520 ??_G / ??_E / ??1
  rows: 61 whose header declares a virtual dtor, 459 whose header text declares no dtor of the class (inherited or none; header lane
  unless the base's virtual dtor serves).
- Ranking: rows whose header has a landed includer; first family the C3DMeshFile*/C3DAnimFile*Chunk GetChunkInfo / GetChunkDescription /
  CreateNewInstance rows (landed NF318 switch-route siblings: 0x00AB9C30, 0x00AC62B0, 0x00AAB6B0 on the same headers).

## Run dirs (21 rows, all full gates)
| run | item | rows | units | agree_pdb |
|---|---|---|---|---|
| U2 | 2 (F541-3) | 0x005DC230 + binders 0x00861A80 0x008D6CB0 0x008D6E80 0x008D6F20 0x008D6DA0 0x00862780 0x006929C0 0x008D6FF0 0x008D70A0 0x008D8B00 0x008D8DD0 | one: 005dc230 | +1 |
| R1 | 1 | 0x0093C6D0, 0x00402130 | own | +2 |
| E1 | 1 (RULINGS_NEEDED NF544-1) | 0x00695690, 0x00695400, 0x006955F0 | own | +3 |
| C3 | 3 (P5a) | 0x00AA96B0 + 0x00AA9910; 0x00AAEA90; 0x00AAACD0 | 00aa96b0 (both rows) / own / own | +4 |

## Item 2 -> U2 (the GetTimeToBlendIn unit)
- Compiled census of the 18 HEAD sources that name GetTimeToBlendIn (llvm-nm, evidence/census/u2_gettimetoblendin_head.tsv): 0x005DC230
  had five spellings bound in the table, and the old spellings are emitted by: PAV const 0x00861A80 0x008D6CB0 0x008D6E80 0x008D6F20 (the
  brief's four); QAEJPAV (non-const) 0x008D6DA0 0x008D6FF0 0x008D70A0 0x008D8B00 0x008D8DD0; PBV 0x00862780; the stand-in ?Method@Foo@@QAEJJ@Z
  0x006929C0 (+0x74 = Ego_r CCreatureActionBase::PAnimEntry, a CCountedPointer<CAnimationEntry>; the call target is 0x005DC230's own row).
  0x008D6780 declares the PAV member but never calls it. All 11 are respelled to `GetTimeToBlendIn(const CThing&) const` with `*thing`, so
  no landed object emits an old spelling afterwards and the target closes (5 -> 1 spelling). Each binder is independent text; dropping one
  only narrows (stated in tracker/EXPECT_NF544.txt).
- Caller check (evidence/callers_005dc230.txt): the 20 retail call sites of 0x005DC230 sit in the 11 U2 binders, the four rows that
  already emit the ABV spelling (0x00665860, 0x00753630, 0x008619C0, 0x008D6AC0), and one unlanded function from 0x008E9B70: no landed
  binder outside the census, so the ?Method@Foo delete is covered.
- TABLE_CHANGES: 4 deletes (the PAV / PBV / QAEJPAV / ?Method@Foo pairs on 005dc230, each now a duplicate of the ABV line witnessed by
  0x008619C0, NF517). apply_table --dry: misses 0, multi-target 21 = 21.
- Binders keep their landed Leaf lines (five are short forms, e.g. `AnimUpdate`); RESULTS / SELF_SYMBOLS give the full rec self.

## Item 1 -> R1, E1 (21 rows screened; 6 probed; 5 ported)
- 0x0093C6D0 SetWhatsThatAnimation: private + const CTCPerceiveThing* (row-local model; the T3 callee IsStillRunnable keeps its landed
  spelling through a const_cast: the call pair is unchanged). 0x00402130: TestDirForValidFilePermissions (Ego_r + FableWin, same
  signature; the landed caller 0x00402510 binds it here; the old name is in no name source). NF542-2's call-target kind: Ego_r.exe GFMain
  (0x004026E0) calls ?TestDirForValidFilePermissions@@YIKABVCWideString@@@Z (0x004022C0) three times, and retail GFMain 0x00402510
  (agree_pdb, ?GFMain@@YIJPAUHINSTANCE__@@PADH@Z) calls 0x00402130 three times (objdump of both exes; the user-data, save and
  My Documents directory checks); Ego_r's TestDir sits just before GFMain as retail's does: catalog relabel (CATALOG.tsv, relabel.tsv).
- E1: the three CActionEvent ctors take the PDB (long, CThingCreatureBase&, CGameCameraManager&) arguments; the row-local novtable base's
  +0x0C / +0x10 fields become CThingCreatureBase* / CGameCameraManager* (Ego_r PThing / PCameraManager), no offset or sizeof change
  (evidence/layout/LAYOUT_E1_manual.txt). Kept in their own run dir: RULINGS_NEEDED NF544-1. The PDB ctor spellings are FableWin-only (t_ALLb
  status/ONE_PDB.tsv: one-PDB names, used as proven, no descriptive line); so is C3's 0x00AAACD0 self.
- E1 objects: ??_7 / ??_G / ??_E of each class are identical HEAD v new (objcmp lists only the ctor spellings), so no vftable definer set
  changes.
- 0x00B98A50 probed clean but held (F544-12: five landed objects define the PDB ctor as a pick-any copy from the header's inline branch).
- Not probed (budget / ports): F544-1..11 (15 rows).

## Item 3 -> C3 (P5a chunk family on its engine headers)
- Form: the NF318 switch-route form of the landed 0x00AC62B0 / 0x00AB9C30: the header's retail switches, FABLE_RETAIL_CCHARSTRING (+
  _CONCAT_STRING where the body adds two CCharStrings, + the header's _METHODS opt-in for Material's GetName), fable_string.h, the class
  header, bodiless GFFloatToCharString / GFIntToCharString declarations, the body on the real class with `const CCharString`.
- 0x00AA9910 calls 0x00AA96B0 non-virtually: one unit; TABLE_CHANGES replaces 0x00AA96B0's line (witness 0x00AA9910) old -> new spelling;
  apply_table --dry misses 0, 21 = 21. 0x00AAEA90 and 0x00AAACD0 both defined ?GetChunkDescription@C3DAnimFileHelpersChunk@@QBE?AV.. at HEAD
  (a HEAD duplicate, link set 0: DUP); each now defines its own class's spelling (link duplicates 2 -> 1; the other is HEAD's
  ??0C3DMeshFileHelperPointChunk 0x00AA9DA0 / 0x00AA9B20 debt).
- 0x00AAACD0's test links the row object: tests/00aaacd0_test.cpp follows the new class and virtual const declaration (asserts
  unchanged); vland new PASS.
- Census (work/cen_A: 262 HEAD sources naming every touched class / member, 0 compile failures; evidence/census): the HelperPoint /
  DummyObject / Helpers old spellings are emitted by no landed object outside C3; the ConvexVolume / Material ones are (F544-13: held).
- Identity (C3): each new self is the RTTI vftable slot name of its address (base1 rec `rtti` field); 0x00AAEA90 / 0x00AAACD0 are
  byte twins whose HEAD texts both described the AnimFile one: the rtti field names C3DAnimFileHelpersChunk at 0x00AAEA90 and
  C3DMeshFileHelpersChunk at 0x00AAACD0.
- Probed and held: 0x00AA9AD0, 0x00ABFBF0 (F544-13), 0x00AC51D0 (F544-14). Not probed: F544-15 / F544-16.

## Gates (all four run dirs; evidence/ in each)
- vland strict (LANDVERIFY_STRICT_HEADERS=1) HEAD = new: U2 / R1 HEADER_POLICY both (not worse); E1 RELOCATION_MATCH PASS both; C3
  HEADER_POLICY -> RELOCATION_MATCH PASS (better). Non-strict: RELOCATION_MATCH PASS HEAD and new for all 21 (tests PASS).
- Leaf raw-equal 21/21 (objcmp), .drectve EQUAL 21/21. objcmp: the self (or the binder's callee) spelling only; E1 also the inline
  novtable base ctor's pick-any spelling (NOADDR, leaf n / reach n).
- pk_all --leaf --addrs, HEAD and new: 0 NEQ copies in any object (no leaf-referenced NEQ copy anywhere: nothing for land_check's pk stage
  to stop on). The leaf-referenced copies are the EQ ?LowerBound<ETCInterfaceType> pick-any (0x004365B0) in 0x00862780 and 0x008D8DD0, identical at HEAD.
- name_gate: U2 one finding fewer per row (the five short-Leaf binders rerun with the full rec self, as HEAD: SUMMARY_full.txt); R1
  0x0093C6D0 11 -> 10, 0x00402130 LEAF_MISMATCH both sides (name_gate compiles without the catalog /Gr: like for like); E1 one fewer each;
  C3 FAIL(7/9/3/3) -> PASS 4/4.
- Callee pairs (witness501s grade_src relpairs, evidence/callee_diff.tsv / callee_abs.tsv): only the intended respells; absolute: every new
  pair tabled or the target's self, except C3's new HelperPoint pair, which TABLE_CHANGES adds (replace). 0x00402130's grade_src reads
  DIFFER(391v372) HEAD and new alike (grade_src without the catalog /Gr; vland with it: RELOCATION_MATCH), so its spec uses its table pairs.
- Definer link (EXPECT stated before each control: evidence/link/EXPECT_link.txt + strongdefs.txt): unit +0 in all four (C3 2 -> 1);
  controls +1 each, the planted self, as stated.
- Slots: only E1's objects emit vftables; their slot pairs (??_E / v00, 6 missing) are identical HEAD v new (pairs_head_v_new.txt): HEAD
  debt, not added (R527-1).
- Layout: U2 SAME_FIELDS 12/12; R1 0x0093C6D0 SAME_FIELDS (0x00402130 a free function); E1 manual clang dump SAME offsets, sizeof 32 / 36 /
  32 equal; C3 FIELD_MOVED = the base chain only, every field the bodies read at the same offset, sizeof equal (LAYOUT_MANUAL.tsv).
- T3: no rows.txt address in T3 columns 2 / 3; five reason-text mentions pulled and restored (T3_PULL.tsv: 1050, 1060, 1199, 1362, 1363).
- Hash-keyed lists: no line names any row.

## Tracker (EXPECT first: tracker/EXPECT_NF544.txt; out: tracker/out)
- ALL (spec_ALL_b): agree_pdb 32,329 -> 32,339 (+10), exactly the ten EXPECTED_MOVES; 6 narrowings to 1 spelling, 4 rtti_identified
  closes, 0 NEW_SPLIT. Per run: U2 +1, R1 +2, E1 +3, C3 +4. The first U2 / ALL sandbox read the five short binder Leaf lines as selves
  (spec artifact: 4 standin, 1 agree_unverified); the self_symbols table keeps the full symbol with leaf_given (as 0x008D6CB0 today), so the
  rerun spec uses the rec self (work/specs/spec_*_b.json).

## Process notes / departures
- One early command redirected a throwaway `cat` of NF541's rows.txt files into `/tmp/x` (outside my folder; a slip in a pipe I then
  rewrote into work/nf541_rows.txt). It cannot be removed without rm; it holds only addresses. Nothing else was written outside the folder.
- One command started with `sleep 0` (a slip against the brief); the classifier refused it and it did not run. Not repeated.

## Close-out
- All 21 run-dir locks released (LOCKS.txt: 29 RELEASED, 0 LOCKED). orig/ (42 files) cmp-equal to the tree at release; marker absent.
- Superseded tracker sandboxes, census objects and link outputs cleared with clean.py; base1 and t_ALLb kept (work/trk) for the compare.
- Stop rule: 21 rows ported (>= 15); the half is not exhausted (the P5a chunk family and the item-1 ports remain, FOLLOWUPS).
