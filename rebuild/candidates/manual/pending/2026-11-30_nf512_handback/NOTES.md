# NF512 notes (2026-11-30)

Setup: NF511's tools/ and tracker/ copied into this folder, agent paths and lock-owner strings respelled to agentNF512 / NF512
(new: tools/base512.sh, tracker/trackdry512.sh, tracker/ns512.py = a fresh git-free tracker copy of today's tree). Base tracker
run work/trk_base0: agree_pdb 31,903 (equals the NF511 landing README).

## Item 1: batch R1 (0x0049E740 self respell, F511-1)
- Expected move, stated before any run: 0x0049E740 split_fixable -> agree_pdb (agree_pdb 31,903 -> 31,904, split_fixable -1);
  0x013CAA28 stays split_fixable at 2 spellings (PClass, and g_DriveManager via 0x009A60D0); 0 new splits; no other rec moves.
- PDB spelling, two sets: Ego_r `?DeleteCheckPointSave@CWorld@@SIXXZ` (egor_pdb_names line 3715, Ego_r address 004a7d60) and FableWin
  the same string (fablewin_pdb_names line 17604); Ego_d carved names have no DeleteCheckPointSave member (only the datum
  GDeleteCheckPointSaveOnInitWorld). engine/CWorld.h declares it public static FABLE_FASTCALL under
  FABLE_RETAIL_CWORLD_QUEST_COMPLETION_SAVE_PASS26, which sits inside the FABLE_RETAIL_CWORLD (retail) branch only; the flat branch
  (the HEAD row's) has no declaration.
- Edit (spelling 1 of 2 allowed; the first passed): `#define FABLE_RETAIL_CWORLD` + `#define FABLE_RETAIL_CWORLD_QUEST_COMPLETION_SAVE_PASS26`
  above `#include "engine/CWorld.h"` (R483-3 / R490-1: a landed opt-in on a header the row already includes); the stand-in
  `struct CWorld_Methods : CWorld` goes and the row defines `void FABLE_FASTCALL CWorld::DeleteCheckPointSave()`; the retail branch
  pulls in fable_string.h, so the row's local CWideString / `operator+(const CWideString&, const wchar16*)` copies go (the header's
  default branch declares the same out-of-line ~CWideString / operator+ spellings) and the `(const wchar16*)` cast on L".hs" is dropped.
  The other local models (CAFile, CUserProfileManager, CTBaseSingleton, CDriveManager) are unchanged HEAD debt. Leaf ->
  `?DeleteCheckPointSave@CWorld@@SIXXZ`. Test unchanged (self-contained; it does not include the row).
- Gates (batches/R1/evidence): precheck clang PASS (HEAD row, new row, the unchanged test). vland HEAD = new RELOCATION_MATCH PASS (WINS
  line names the new self). objgate (gate505) ALL_EQ under the rename (5 sections); `.drectve` sha equal HEAD v new; section list equal;
  llvm-nm symbol diff is exactly the self (old out, new in). Strict (r449d) HEADER_POLICY both sides with the same four
  SHARED_HEADER_AVAILABLE warnings (CAFile, CDriveManager, CTBaseSingleton, CUserProfileManager: HEAD debt, RHP6-1); no new warning.
  pk_all `--leaf` (HEAD `# leaf` = the old self, new `# leaf` = the new self, R506-4): 0 NEQ both sides; 2 NOADDR pick-any copies each
  side, the same two, neither leaf-referenced. Leaf RAW_EQUAL (leafraw511). name_gate NO_WORSE (the only gained symbol is the self, a
  PDB name). Callee differential and absolute PASS (7 pairs, all SELF, data included: PClass at 0x013CAA28 unchanged). `??_7` / `??_G`
  definers PASS with the planted control FLAGS; symbol-table read for `??_7` / `??_G` / `??_R`: HEAD 0, new 0, planted reader file 1
  (RHP16-4: the retail-branch CWorld is polymorphic, but the row defines no ctor / dtor, so no table is emitted).
- Layout (R484-1; layout505 NO_DUMP because CWorld_Methods is gone): direct clang dumps (tools/lay511.sh, evidence/layout/): HEAD flat
  CWorld / CWorld_Methods sizeof 408 align 1, new retail CWorld sizeof 408 align 8; of the 113 direct members on each side 109 share a
  name, 0 of them move; the 4 that differ are the flat branch's base / CWideString stand-ins (`__vftable`, `_base_0x04`,
  `*_PStringData`) against the retail bases and CWideString members. The class is only the static member's scope (no field read).
  Coordinator check: "SAME" is read as 0 named fields moved, sizeof equal.
- Census, old spelling scoped by type (R504-5): the 18 rows naming CWorld_Methods compiled at HEAD (tc_R1c): only the HEAD self defines
  `?DeleteCheckPointSave@CWorld_Methods@@SIXXZ` (sec 7, the planted control: the unit replaces it); the other 17 neither define nor
  bind it; no reloc_bindings line names it; ref_scan505 NONE. New spelling: the R508-2 class census is 2,475 CWorld text namers, so it
  was scoped to the member's text namers (RHP14-5: no inline body in rebuild/include names DeleteCheckPointSave; the only include hit is
  the bodiless declaration): ref_scan505 REFS 0x004A0CD0 / 0x004B1D30, and tc_R1c shows both bind it UND (sec 0), neither defines it;
  the no-token control 0x0049D770 (a CWorld namer through engine/CWorld.h) has no hit. The two tests naming the member are
  self-contained (no row include, R508-1). RULINGS_NEEDED R512-1 asks for the scope.
- Definer link (RHP8-6), stated before the run (evidence/deflink_expect_stated.txt), one object per TU: HEAD {HEAD self, 0x004A0CD0,
  0x004B1D30}: duplicates 0, `?DeleteCheckPointSave@CWorld@@SIXXZ` UNRESOLVED (2 refs); new {new self, same two}: duplicates 0,
  NOW_RESOLVED to 0x0049E740, the stand-in RESOLVED_TO_GONE; plant (a second new self object, 1 strong external definition): 0 -> 1, the
  LNK4006 on `?DeleteCheckPointSave@CWorld@@SIXXZ`, as stated. No landed row's Leaf is the new self (grep 0).
- Table: the two lines the row witnesses (DeleteFileW -> 0x009E4BC0, GetAutoSaveCheckPointPathName -> 0x00408040) REPRODUCED from the new
  object; the `?DeleteCheckPointSave@CWorld@@SIXXZ -> 0049e740` line (witness 0x004A0CD0, outside the run, unchanged) stays; five
  bindings are sidecar (already witnessed elsewhere). No TABLE_CHANGES, no hand line. xrcheck438 / xr2 read BAD only because a self
  rename puts no relocation to the self in its own leaf (N/A for a self row; the old spelling is absent).
- Hash-keyed list: datum_witnesses.tsv line 55 (NF511 P6, row 0x0049E740, hash de483494... = the HEAD row_sha1, checked) is voided by
  the edit; DATUM_WITNESSES.tsv carries its REPLACEMENT (same row / datum / symbol, row_sha1 8769c837..., raw sha1 = row_sha1 since the
  row includes no compiled row; the overlay put it in place of line 55, not beside it). No T3 line, einit list or descriptive line names
  the row. SELF_SYMBOLS.tsv: the line replaced (CWorld_Methods -> CWorld). Catalog unchanged (label already CWorld::DeleteCheckPointSave,
  Module CWorld). purity genuine -> genuine.
- Tracker dry run (same tree, ns512.py, overlay = row + SELF_SYMBOLS + DATUM_WITNESSES; tracker/compare/trkcmp_R1.txt, full rec diff
  batches/R1/evidence/recdiff_R1.txt): exactly as stated: 0x0049E740 split_fixable -> agree_pdb (agree_pdb 31,903 -> 31,904,
  split_fixable 4,146 -> 4,145, T3 -1); 1 changed rec; 0 new splits; 0x013CAA28 unchanged at 2 spellings.
- lint499 OK (accept 1, table 0); origcheck506 0 stale. head/payload.json = the HEAD recheck payload (row and test equal orig/).
- Ready to land: R1 (1 row).

## Item 2: batch S2 (0x00CA3EF0 as the lsp.c unit's fifth thin row, R511-5) -- ACCEPT 1 row, landing-ready
- Expected, stated before the runs: s_unit_check 245 checked, 0 failed, one unit (owner 0x00CA4570, now five thin members); tracker 0
  moves (the self is unchanged and already one spelling); definer link: exactly the `@vorbis_invsq2explook@4` LNK4006 goes; plant +6.
- Row: NF511's filed text `batches/L1/variant_00ca3ef0/rows/00ca3ef0.cpp`, unchanged (its orig/ equals today's HEAD row and test):
  HEAD first line, Leaf `@vorbis_invsq2explook@4`, the HEAD Retail / Identity comment, the TU note and the owner include. The owner is
  NOT edited (it already defines the body; no comment touched, so no includer's hash moves): the overlay is an empty include dir.
  UNITS.tsv: 0x00CA3EF0 unit 0x00CA4570 kind S (the owner is not in the run; land_scripted treats an S member as no binder).
  CATALOG_FIELDS.tsv: 0x00CA3EF0 CompilerFlags `-` -> `/O2 /Oy /W3 /O2 /Oy /QIfist` (the owner's, character for character); Module is
  already libvorbis. Test unchanged (self-contained). No portable row driver names the row.
- Gates (batches/S2/evidence; chainS511 with OVL_INC = work/ovl_empty/include, the overlay exported for the new-side vland / strict /
  strict-leaf only): precheck clang PASS (HEAD row, thin row, test). vland HEAD (the standalone row) = new (the thin row)
  RELOCATION_MATCH PASS; the new payload took the owner flags (CATALOG_FIELDS applied to the new payload only). Strict-leaf
  (LANDVERIFY_STRICT_LEAF=1) new: grades its own Leaf, PASS. Strict (r449d): PASS both sides (the owner's verdict is the gate,
  R500-3: owner unchanged). name_gate NO_WORSE (owner unchanged). Leaf RAW_EQUAL. pk_all `--leaf=@vorbis_invsq2explook@4` (both `# leaf`
  lines name it): HEAD 0 copies; new 8 copies, 0 NEQ: the owner TU's own functions, EQ at 0x00CA3B10 / 3E50 / 3EA0 / 3F00 / 4570 (the
  `_vorbis_ftoi@8` second line is the 0x00C89BE0 static, EQ) and the two os.h fpu statics NOADDR; none leaf-referenced. Callee
  differential and absolute PASS (1 pair, the same DEBT pair `_INVSQ2EXP_LOOKUP` at HEAD); `??_7` / `??_G` definers PASS with the
  planted control FLAGS.
- Objects (evidence/OBJSEC.txt): the new thin object v the owner object: OTHER_SAME, symdelta 0. HEAD standalone v new thin: leaf
  section equal, `.drectve` equal; the thin object gains exactly the owner TU's other definitions (five functions and nine `__real@`
  constants, all already defined by the landed owner) and the four lookup-table / frexp references.
- purity (evidence/PURITY.txt): every row of the unit as at HEAD: 0x00CA3EF0 genuine -> genuine (no Retail-asm line at HEAD, none
  added: its function runs no asm), 0x00CA4570 and 0x00CA3B10 retail_asm with their `// Retail-asm:` lines untouched, the three other
  lookups genuine.
- s_unit_check (tools/sunit510.py; sandbox root work/sunroot with the catalog line applied by catsandbox506; SUNIT_OVL = the thin text;
  --objdir = the new objects): `OK owner 00ca4570 members 00ca3b10,00ca3e50,00ca3ea0,00ca3ef0,00ca3f00 (DEF ok)`; 245 checked, 0 failed
  (repo baseline 245, 0 failed). Controls: a planted Leaf -> FAIL (`not a full symbol`); the thin text without the catalog line ->
  FAIL (`CompilerFlags '' != owner`), so the CATALOG_FIELDS line is required.
- Definer link (RHP8-6 / R509-1), stated first (evidence/deflink_expect_stated.txt), one object per TU: HEAD 6 objects (owner TU,
  standalone 0x00CA3EF0, 0x00CA36E0, 0x00CA39C0, 0x00C8BB20, 0x00C8BEE0) v new 5 (the thin object = the TU, same four). Measured
  duplicates 10 -> 9 (stated 9 -> 8: the HEAD set also carries `@floor0_inverse2@16`, 0x00CA39C0 v 0x00CA36E0, on both sides; HEAD
  debt outside this unit, not in my stated count); the delta is exactly as stated: only `@vorbis_invsq2explook@4` goes; the unresolved
  list is identical both sides; no definer change. Plant (the HEAD owner object, 6 strong external definitions): 9 -> 15, +6 as stated,
  the six TU functions.
- Census (R508-2 sources; no self respell, so no old spelling): ref_scan505 over the six unit symbols, unit rows excluded:
  `_vorbis_ftoi@8` in the three vorbisfile rows (their statics, `t`), `@vorbis_lsp_to_curve@32` in 0x00CA36E0 / 0x00CA39C0, the other
  four NONE; all in the link set (tc_S2c symbol read: the floor0 rows bind it UND).
- Table: the one line the row witnesses (`_INVSQ2EXP_LOOKUP -> 0x013AC4F0`) REPRODUCED from the thin object; no change, no hand line.
  No hash-keyed list, T3 line or HOLDS line names 0x00CA3EF0; the owner's hash does not move.
- Tracker dry run (same tree, ns512, overlay = the thin row; CompilerFlags do not reach the tracker): 0 status changes, 0 changed
  recs, 0 new splits, as stated (tracker/compare/trkcmp_S2.txt, evidence/recdiff_S2.txt).
- lint499 OK (accept 1, table 0; the s_unit_check address lists are comma-joined because its byte-run scan reads a six-address list
  as bytes); origcheck506 0 stale.
- Ready to land: S2 (1 row). What it closes: the HEAD LNK4006 duplicate of `@vorbis_invsq2explook@4` (R511-5's open point).

## Item 3: the 0x00693EF0 identity table (R511-1) -- IDENTITY_00693EF0.tsv, a table only, nothing generated or locked
- label_trust.py (read first: it writes nothing): GENERATED_NAME (a `~` label is never trusted by rule); module CCreatureActionBase,
  pair count 1. The landed row notes the earlier catalog label CPhysicsMeshInfo::~CPhysicsMeshInfo as propagated, and
  labels_identity_corrections_2026-10-19 already renamed it on the vftable store.
- PDB names (searched by spelling and object order, not by address): Ego_r and FableWin both `??1CCreatureActionBase@@UAE@XZ`, each in
  creature_action_base.obj beside the class's three constructors (retail: the three ctors 0x00693B30 / C70 / DC0 directly precede
  0x00693EF0). Ego_d's carved set cannot hold a two-set name; it has the class's `??_7` / `??_E` / RTTI names. EgoCore is not on this
  lane (recorded, not guessed). The rival `??1CPhysicsMeshInfo@@UAE@XZ` (both sets, lib_mesh_data_bank.obj, 43 B in Ego_r) is retail
  0x00A24F30.
- Identity evidence beyond names: 0x00693EF0 writes CCreatureActionBase's vftable 0x01259D24 to [this] (tools/vtstore512.py; 0x00A24F30
  writes CPhysicsMeshInfo's, then CMeshDataBankEntry's); 289 B against Ego_r 273 B / 43 B; the binders' base subobject is 0xA8 B = the
  retail CCreatureActionBase (Ego_r 180 B less three 4-byte STLport differences), never the 16-B CPhysicsMeshInfo.
- The 9 binders (tools/binders512.py --all, capstone, mnemonics and offsets only): 8 are slot 0 (deleting destructor) of a
  CCreatureAction_<X> vftable and 0x008ABAA0 is ~CCreatureAction_SitDown itself; every <X> has CCreatureActionBase@0 as its direct RTTI
  base; every one passes this+0x0 to 0x00693EF0 (8 calls, 1 tail jmp) after destroying its own members at exactly the Ego_r layout
  offsets minus 12 (CIntelligentPointer pairs at +0xA8 / +0xB0, CCharString pairs at +0xBC / +0xC0 or +0xB0 / +0xB4, a CCountedPointer
  at +0xA8). The destroyed member at the call is the CCreatureActionBase base subobject in all nine: normal base-destructor calls
  (R481-7), not calls of ~CPhysicsMeshInfo.
- Callers overall (tools/callers512.py): 434 rel32 sites in 321 functions (the row's "434 callers"); 108 are vftable slots of
  CCreatureActionBase descendants, 1 its own deleting destructor, 87 slots of action / AI-state classes that build actions on the stack,
  125 not slots; none in the CPhysicsMeshInfo family. The tracker's split at 0x00693EF0 is 0x0093A5C0's made-up intermediate
  CCreatureAction_PlayAnimationBase (no PDB name, layout or RTTI).
- Fold (tools/fold512.py, length and sha1 only): 289 B; 27 same-length bodies, 0 raw-equal, 0 equal after masking image-address and
  rel32 operands: not a fold. Control: the method finds the 14 twins of the 54-B binder shape at 0x0062DA90.
- Route proposed (no edit): the binders' stand-in base becomes CCreatureActionBase from engine/CCreatureActionBase.h (its `virtual
  ~CCreatureActionBase();`), each model becomes CCreatureAction_<X>; that flips each binder self to the PDB `??_G` / `??_E` / `??1 UAE`
  and emits `??_7<X>`, so it is the R499-6 / R507-2 destructor-class route on a header class: header lane, one class per unit. A
  name-only swap on the non-virtual stand-in would bind `??1CCreatureActionBase@@QAE@XZ`, which no PDB set has. 0x0093A5C0 goes as its
  own caller respell (closes 0x00693EF0's split). After all nine, 0x00A24F30's QAE -> UAE letter has no outside namers. Rows:
  0x0062DA90, 0x0078AF00, 0x007ED830, 0x0084AAE0, 0x0084B270, 0x0084B2B0, 0x0084B3E0, 0x008ABAA0, 0x0092E3E0; then 0x0093A5C0; then
  the CPhysicsMeshInfo unit (0x00A24F30 / 0x00A2B740 and CENSUS_DTOR's namers). No table line to delete (the nine bindings were never
  recorded); none to add.

## Hand-back summary
- Ready to land: S2 (1 row, 0x00CA3EF0 thin row of 0x00CA4570), unconditionally; R1 (1 row, 0x0049E740 self respell) on rulings
  R512-1 (its new-spelling census is member-scoped, not R508-2's class-wide 2,475 rows) and R512-2 (layout read as 0 named fields moved). Combined tracker dry run
  (both batches in one overlay, tracker/compare/trkcmp_ALL.txt): 0x0049E740 split_fixable -> agree_pdb, 1 changed rec, 0 new splits;
  agree_pdb 31,903 -> 31,904.
- Coordinator checks: R1's DATUM_WITNESSES line REPLACES datum_witnesses.tsv line 55 (same row / datum; hash recomputed with
  row_sha1 at landing); R1's self_symbols.tsv line 2269 is replaced (CWorld_Methods -> CWorld); S2's CATALOG_FIELDS CompilerFlags line is
  applied before the lander (s_unit_check fails without it: evidence/sunit/sunit_S2_noflags_control.txt); s_unit_check after landing:
  245 checked, 0 failed, the lsp.c unit with five members; purity over the lsp.c unit unchanged (evidence/PURITY.txt); R512-1 / R512-2.
- Item 3: IDENTITY_00693EF0.tsv (route proposal; nothing generated).
- Departures (RHP4-7): the two batch tests were prechecked after their row locks were claimed (the brief's order is test first); the
  21 R1 census rows and 5 S2 link-set rows were prechecked (clang PASS) before their census compiles, which took no locks.
- After HP18 landed (3da12c44f2): no R1 / S2 row or census row reaches CSymbolMap.h or CPlayerGui.h (clang -M: 0 hits); origcheck506 0
  stale; ns512 regenerated and the combined dry run repeated on that tree (trkcmp_ALL2.txt): the same single move, 1 changed rec (agree_pdb 31,906 -> 31,907 on that tree; HP18 moved the base from 31,903). HP19's
  locks do not overlap mine. R1's DATUM_WITNESSES hash rechecked with ns512.row_sha1 through the overlay: 8769c837... (equal).
- Item 3 additions after review: six of the nine classes have their own engine header; their ctor / ??_7 emitters are not enumerated;
  0x008ABAA0's class rests on layout fit plus a binder spelling (one source; its SitDown slot 0 0x008AC330 calls the base dtor
  itself); R512-3 asks for the route decision.
- Census evidence copied into batches/<n>/evidence/census/ and pre_*.log; no oracle.tsv in any batch.
- Locks: 0x0049E740 and 0x00CA3EF0, released at hand-back (LOCKS.txt). None held.
