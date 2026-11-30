# NF511 hand-back notes (2026-11-29)

Setup: NF510's tools/ and tracker/ scripts copied into this folder, agent paths and lock-owner strings respelled to agentNF511 / NF511
(new tools: chain511.sh, leafraw511.py, lay511.sh, riprem511.py, queue_dlP6.sh, trackdry511.sh, ns511.py = a fresh git-free tracker
copy). Base tracker run work/trk_base0 on today's tree: agree_pdb 31,902 (equals the NF510 landing README).

## Item 1: batch P6 (0x0049E740 CWorld::DeleteCheckPointSave, F510-1, P5 form) -- ACCEPT 1 row, landing-ready
- Edit: the stand-in `extern CCountedPointer<CDriveManager> g_DriveManager` (and its `engine/CCountedPointer.h` include) go;
  `#include "engine/CTBaseSingletonNoDefaultAlloc.h"` and `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().DeleteFileW(...)` at both
  calls. The callee `DeleteFileW` / `EDriveReturn` spelling is unchanged (the row witnesses the 0x009E4BC0 line). The partial Leaf
  `DeleteCheckPointSave` is completed from the rec dump to `?DeleteCheckPointSave@CWorld_Methods@@SIXXZ` (R507-4), which equals the
  new object's DEF symbol (pk `# leaf` line, vland WINS line). The self is NOT respelled (datum only; the self respell to CWorld is
  F511-1).
- Premise (reloc_identity on today's HEAD object, evidence/PREMISE_RI.txt): the HEAD leaf binds
  `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A` at 0x013CAA28 (2 dir32 relocations); the new leaf binds
  `?PClass@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@0V?$CCountedPointer@VCDriveManager@@@@A` there (the same 2); every other pair
  is identical.
- Expected move, stated before the tracker run: 0 status moves, 0 new splits. 0x013CAA28 stays split_fixable at 2 -> 2 spellings
  (PClass, and `?g_DriveManager@@3V...` from its only table witness 0x009A60D0), because reloc_bindings never recorded 0x0049E740's
  binding. The narrowing is in the binders only: the objects that bind `g_DriveManager` go {0x009A60D0, 0x0049E740} -> {0x009A60D0}
  (definer link: UNRESOLVED 2 -> 1). 0x0049E740's own rec does not move (self unchanged).
- Gates (today's tree): precheck clang PASS (HEAD row, new row, the unchanged self-contained test). vland HEAD = new RELOCATION_MATCH
  PASS. Strict (r449d) HEADER_POLICY both sides with the same three SHARED_HEADER_AVAILABLE warnings (CUserProfileManager,
  CTBaseSingleton, CDriveManager: HEAD debt, RHP6-1). objgate NOT_EQ only by the P4 / P5 form: dropped the NOADDR pick-any
  `??C?$CCountedPointer@VCDriveManager@@@@QBEPAVCDriveManager@@XZ` (no PDB set names it), added NOADDR pick-any
  `??D?$CCountedPointer@VCDriveManager@@@@QBEAAVCDriveManager@@XZ` and `?Get@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@SIAAVCDriveManager@@XZ`
  (both FableWin names, as P5). Leaf RAW_EQUAL under the datum rename (tools/leafraw511.py: leafraw506 reads selfren's datum line as the
  HEAD leaf; fixed to fall back to the unchanged self). Layout (tools/lay511.sh, direct clang dump; layout505 NO_DUMP on this row's
  harness): HEAD v new SAME (CWideString 4, CWorld_Methods 408). name_gate NO_WORSE. pk_all `--leaf` (both `# leaf` lines name
  `?DeleteCheckPointSave@CWorld_Methods@@SIXXZ`): 0 NEQ both sides; copies 1 -> 2, all NOADDR, none leaf-referenced. Callee
  differential PASS and absolute PASS (7 pairs, all SELF, data included); `??_7` / `??_G` definers PASS with the planted control FLAGS.
  xrcheck OK (the rename binds 0x013CAA28). newname census: 0 conflicts.
- Definer link (RHP8-6), stated before the run (evidence/deflink_expect_stated.txt): 24 objects a side (the row + the 24 landed text
  namers of CDriveManager / g_DriveManager, recompiled at today's HEAD; 0x0122A830 is 0x01224160's thin row: its text includes
  `../src/compiled/01/22/staticinit_gCStatic0122a8300122a830_01224160.cpp`, so one object per TU).
  Result: duplicates HEAD 1 -> new 1 (the same HEAD duplicate `?GetDriveFromPath@CDriveManager@@AAEGPBG@Z`, 0x009E4DA0 v 0x009E4C70:
  HEAD debt, outside this unit), 0 over HEAD; unresolved `g_DriveManager` 2 -> 1 (0x009A60D0 alone); PClass resolves to 01224160.obj;
  the only other diff line is the dropped `??C` copy. Plant +1 as stated (the DeleteCheckPointSave LNK4006; not vacuous).
  linkgate's FAIL line (1 row + 0 definers: NEW_UNRESOLVED 1) is the datum PClass, which only the initializer TU defines (as P5).
- Census: old spelling (scoped by type, R504-5): after the unit only 0x009A60D0 binds `?g_DriveManager@@3V...` (ref_scan REFS, and the
  24-object tcensus HITS). New spelling (R508-2): the 24 text namers above (no header under rebuild/include names CDriveManager except
  engine/CDriveManager.h, which each includer names by its include line), all compiled and in the definer link.
- Table: the two lines 0x0049E740 witnesses (DeleteFileW -> 0x009E4BC0, GetAutoSaveCheckPointPathName -> 0x00408040) REPRODUCED from
  the new object; no table change, no hand line (the `g_DriveManager` line's witness is 0x009A60D0). One DATUM_WITNESSES line (raw sha1
  of the final new row: it includes no compiled row). SELF_SYMBOLS: the line replaced (leaf_given `DeleteCheckPointSave` -> full).
  No T3 line and no hash-keyed list names the row.
- Tracker dry run (same tree, tracker/ns511.py, overlay = the row + SELF_SYMBOLS + DATUM_WITNESSES; batches/P6/evidence/trkcmp_P6.txt
  and a full rec diff): 0 status changes, 0 changed recs, 0 new splits, as stated. 0x013CAA28 split_fixable 2 spellings (PClass via
  0x004A5A40; g_DriveManager via 0x009A60D0); 0x0049E740 split_fixable (its own stand-in self, F511-1). What closes 0x013CAA28 now is
  0x009A60D0 alone (F508-5, header lane, not mine); the g_DriveManager line then deletes with it.
- Departure (RHP4-7, as NF504-NF510): the 24 census / link-set rows (unchanged HEAD rows, no lock) were compiled without a separate
  precheck.

## Coordinator message (HP17 landed at 484f9bd846; HP18 now the header agent)
- HP17's rows 0x007275C0, 0x007086F0, 0x00437930, 0x0043A080, 0x0064E0A1 and the new opt-in header engine/NPlayerGui_CDrawStatUpdates.h:
  none is in P6's row, census or definer-link set (24 CDriveManager namers), none names CDriveManager, CPhysicsMeshInfo or the lsp.c
  functions, and no row of mine includes the new header. P6's tracker A/B compare ran on one tree before the landing (per-address, same
  tree), so it stands; the tracker base and the rsroot catalog / oracle copies are rebuilt before the item 2 / item 3 runs.
- HP18's locks (0x00816000 / 0x00816150 / 0x0040F7E0, the GetSubDef rows, the CDrawStatUpdates rows, 0x00437920 / 0x0064DD4D): none
  overlaps my sets.

## Item 2: one destructor class from PRESCREEN_DTOR.tsv -- no unit built: census written, stopped on three rulings (CENSUS_DTOR.tsv)
- Order by fewest blockers, file reads first (CENSUS_DTOR.tsv has one decision line per prescreen row):
  - every class above CLHFile, and all but two below it, is declared by a shared header (the prescreen's header column; all 43 header-column rows
    checked: each named header exists under rebuild/include and names the class): a header-lane unit (R507-2), skipped (29 rows);
  - the 14 atexit-thunk rows are another shape (a thunk whose self is a class ??1), skipped;
  - CLHFile 0x00ADD1F0 (first headerless): no CLHFile symbol in Ego_r, FableWin or Ego_d; its ??1 is a registered best guess, its 5
    retail slots have no two-set names, so R508-3 cannot be met and a UAE respell would be a new one-set-less best guess: skipped
    (R511-4);
  - CPhysicsMeshInfo 0x00A24F30 (next headerless; HOLDS NF507 DT_hold names this route): taken to the census.
- Compiled census (tools/census_cpmi.sh = ref_scan505 over the 93 landed rows whose text names CPhysicsMeshInfo, compiled at today's
  HEAD, object symbol tables read; evidence/CENSUS_CPMI_REFS.tsv):
  - old `??1CPhysicsMeshInfo@@QAE@XZ`: 10 objects, the dtor row + 9 outside (0x0062DA90, 0x0078AF00, 0x007ED830, 0x0084AAE0,
    0x0084B270, 0x0084B2B0, 0x0084B3E0, 0x008ABAA0, 0x0092E3E0). 9 is under the stop rule's 10.
  - But every one of the 9 binds it at **0x00693EF0** (`??1CCreatureActionBase@@UAE@XZ`, agree_pdb self), not at 0x00A24F30: the row
    comments say so for all 9, and reloc_identity on two census objects confirms it (evidence/CPMI_NAMER_RI.txt, RELOC_NAME warning).
    They are unrecorded stand-in binders of ~CCreatureActionBase (reloc_bindings has no ??1CPhysicsMeshInfo line at all), not callers
    of 0x00A24F30. In a full link their UND is expected to resolve to 0x00A24F30's strong definition (the wrong function; not linked
    here); after a UAE flip nothing would define it, so the flip turns 9 resolved references into unresolved ones (R511-1).
  - new `??1CPhysicsMeshInfo@@UAE@XZ`: 0x00A2AE80 (UninitCopy, a pick-any inline copy). `??_7CPhysicsMeshInfo@@6B@`: 8 objects, the
    unit's 0x00A24F30 / 0x00A2B740 plus 6 copy-construction rows 0x00A26D40, 0x00A2AE80, 0x00A2AED0, 0x00A2C2B0, 0x00A2D190,
    0x00A2C960 (none is a ctor row, so R509-3 as written does not cover them: R511-3). `??_GCPhysicsMeshInfo@@UAEPAXI@Z`:
    0x00A2B740, 0x00A2AE80, 0x00A2C960. `??0CPhysicsMeshInfo@@QAE@XZ`: 0x00A2B740 (its scaffolding factory).
  - Slot completion (R508-3): retail ??_7CPhysicsMeshInfo (0x0129CD50) has 4 slots: ??_G 0x00A2B740, FreeDeviceSpecificResources
    0x00A23900 (inherited), Sizeof 0x00A26370, Reset 0x00A24F90 (all landed agree_pdb selves); the row's local model has 1 (`v00`).
    `?FreeDeviceSpecificResources@CMeshDataBankEntry@@UAEXXZ` and the base's `??1CMeshDataBankEntry@@UAE@XZ` are in FableWin only
    (Ego_r 0, Ego_d 0), so R508-3 ("named in both PDB sets") cannot complete slot 1, and the probe table cannot read all-retail
    (R511-2). Sizeof / Reset / ??1CPhysicsMeshInfo@@UAE@XZ are in both sets.
- So no unit was built and no row of item 2 is locked or changed. The class needs, in order: the 9 ~CCreatureActionBase binders
  respelled as their own unit (F511-2), then rulings R511-2 / R511-3, then the C3-shaped unit (dtor owner + ??_G thin row; the ??_G
  row's scaffolding factory and inline ~X are D-e-like).
- P6 lint499: OK (accept 1, table 0); origcheck506: 0 stale (rechecked after HP17's landing at 484f9bd846).

## Item 3: batch L1 (the lsp.c vorbis_ftoi Option S unit, F509-2 / R509-1 route a) -- ACCEPT 5 rows, landing-ready
- Byte work first (batch L1o: the owner alone, HEAD v new; spelling 1 of 2 allowed): 0x00CA4570's own `(int)f` /QIfist copy is
  replaced by the landed 0x00CA3B10 body verbatim (`long i; VORBIS_FTOI(i, f); return i;`, `#include "libvorbis/vorbis_ftoi.h"`),
  kept `__declspec(noinline) __stdcall` and external, and moved INSIDE the TU's `extern "C" { }` block (the block now opens before it;
  the lookup.c table declarations already carry their own `extern "C"`). Result, first spelling:
  - vland HEAD = new RELOCATION_MATCH PASS at the owner's leaf `@vorbis_lsp_to_curve@32`; leaf RAW_EQUAL (leafraw511);
  - pk_all `--leaf=@vorbis_lsp_to_curve@32` (both `# leaf` lines name it): HEAD 8 copies / 2 NEQ (`_vorbis_ftoi@8` NEQ at 00ca3b10
    and ADDR_CONFLICT NEQ at 00c89be0) -> new 8 copies / 0 NEQ: `_vorbis_ftoi@8` EQ at 00ca3b10 (address column 00ca3b10; the
    00c89be0 line is the second table address of the same name, the vorbisfile static), the four lookup copies EQ at 00ca3e50 /
    00ca3ea0 / 00ca3ef0 / 00ca3f00 on both sides, the two os.h fpu statics NOADDR;
  - objgate (gate505) HEAD v new: NOT_EQ only by the data of the `_vorbis_ftoi@8` COMDAT (the copy that now matches retail); every
    other section, the relocations and the symbol set equal. So c2 keeps seeing the asm copy's register use (the leaf is unchanged),
    as the vorbisfile owner 0x00C8BB20 showed. No second spelling was needed.
- Purity (tools/purity511.py = crawl/purity.py classify HEAD v new, the thin rows through the overlay owner): 0x00CA4570 genuine ->
  retail_asm (it now runs the VORBIS_FTOI helper; its new `// Retail-asm:` line cites 0x00CA3B11 `fld` / 0x00CA3B15 `fistp`, the
  0x00C8BB20 precedent); 0x00CA3B10 retail_asm -> retail_asm (its own `// Retail-asm:` line kept, GOTCHAS); the three lookup thin rows
  genuine -> genuine (no Retail-asm line at HEAD, none added: their functions call vorbis_ftoi, they run no asm). Coordinator check
  (RULINGS R511-6).
- s_unit_check (tools/sunit510.py, a sandbox root with the batch CATALOG_FIELDS applied, SUNIT_OVL = the five batch texts,
  --objdir = the new owner object): `OK owner 00ca4570 members 00ca3b10 00ca3e50 00ca3ea0 00ca3f00 ... (DEF ok)`; 245 checked,
  0 failed (repo baseline 244, 0 failed). The C-name members read as implicit (no text-order check), each DEF-checked. Planted
  control (the owner's vorbis_ftoi definition renamed): FAIL `00ca3b10 leaf '_vorbis_ftoi@8' is not a full symbol`.
- 0x00CA3EF0 vorbis_invsq2explook: a landed standalone row whose body the owner also defines strongly (a HEAD LNK4006 duplicate). The
  brief names three lookup thin rows, so it is NOT in L1's rows.txt; its thin-row text is filed in batches/L1/variant_00ca3ef0/ and
  its HEAD object is in the link set (RULINGS R511-5).
- The unit (UNITS.tsv: owner 0x00CA4570; thin rows 0x00CA3B10, 0x00CA3E50, 0x00CA3EA0, 0x00CA3F00, `kind` S): each thin row is its
  HEAD first line, its Leaf (0x00CA3B10's short `vorbis_ftoi` completed to `_vorbis_ftoi@8`, the rec self), its HEAD Retail / Label /
  Callee comment blocks, a TU note and `#include "../src/compiled/00/ca/libvorbis_vorbislsptocurve_00ca4570.cpp"`. 0x00CA3B10 keeps
  its `// Retail-asm:` line (GOTCHAS); the lookup rows had none and get none. CATALOG_FIELDS: the owner's CompilerFlags
  (`/O2 /Oy /W3 /O2 /Oy /QIfist`, character for character) on the four thin rows, and 0x00CA3B10 Module _global -> libvorbis.
  SELF_SYMBOLS: 0x00CA3B10's line replaced (leaf_given `vorbis_ftoi` -> `_vorbis_ftoi@8`). No table change, no datum line, no
  descriptive line, no T3 line names a row, no hash-keyed list names a row; tests unchanged (all self-contained).
- Chain (tools/chainS511.sh: the overlay `FABLE_HDR_OVERLAY` is exported for the NEW vland / strict / strict-leaf runs only, F510-2;
  runpair511 / strictpair511): vland HEAD = new: owner and the three lookup rows RELOCATION_MATCH PASS, 0x00CA3B10 MATCH PASS (HEAD the
  standalone row, new the thin row). Strict-leaf (LANDVERIFY_STRICT_LEAF=1) new: all five grade at their own Leaf (the four thin rows
  as above). Strict (r449d): PASS both sides x5. Leaf RAW_EQUAL x5 (leafraw511; 0x00CA3B10's short HEAD Leaf read as the same self).
  name_gate NO_WORSE x5 (owner 0 -> 0; the owner's verdict is the gate, R500-3: the thin rows' name_gate ran
  without the overlay). pk_all `--leaf` (every `# leaf` line names the row's self): 0 NEQ in all ten objects; the
  owner 2 NEQ -> 0 NEQ (above), each thin row 0 -> 7 / 8 copies, all EQ or NOADDR (the owner TU's own functions). Callee differential
  and absolute PASS x5 (data included; the DEBT pairs are the same at HEAD); `??_7` / `??_G` definers PASS with the planted control
  FLAGS x5. Table: 10 lines REPRODUCED from the new objects (incl. `_vorbis_ftoi@8 -> 00ca3b10` witness 0x00CA3E50, now the thin
  row's owner-TU object), 2 sidecar.
- Objects: each new thin object is section-, relocation- and symbol-equal to the new owner (objsec356 OTHER_SAME, symdelta 0,
  evidence/OBJSEC_thin_v_owner.txt). HEAD v new per row (evidence/OBJSEC_head_v_new.txt): `.drectve` equal x5, leaf section equal x5;
  the owner differs only by the `_vorbis_ftoi@8` COMDAT data; each thin object gains exactly the owner TU's other definitions (all
  landed owner symbols at HEAD, no new name in the tree) and the lookup rows lose their UND `_vorbis_ftoi@8` (now defined in the TU).
- R509-1 gate / definer link (RHP8-6), stated before the run (evidence/deflink_expect_stated.txt), one object per TU
  (tools/deflink504.sh with an explicit set: deflink506 put all four thin objects on the new side, each a full copy of the TU, so its
  run, evidence/link_L1_*.txt, is void and kept only as that record): HEAD 10 objects (the five unit TUs + 0x00CA3EF0, 0x00CA36E0,
  0x00CA39C0, 0x00C8BB20, 0x00C8BEE0) v new 6 (the owner TU + the same five). External definers of `_vorbis_ftoi@8` 2 -> 1
  (evidence/FTOI_STORAGE.txt: HEAD `T` in 00ca3b10 and 00ca4570; new `T` in the owner only; the vorbisfile copies `t` on both sides).
  Duplicates 13 -> 9, exactly the four stated LNK4006 lines gone (`_vorbis_ftoi@8`, `@vorbis_coslook@4`, `@vorbis_invsqlook@4`,
  `@vorbis_fromdBlook@4`); kept: 0x00CA3EF0's `@vorbis_invsq2explook@4` (R511-5) and the eight HEAD ov_* duplicates between the two
  vorbisfile rows (HEAD debt, not this unit). The HEAD -> new diff has no unresolved or definer change (the floor0 callers'
  `@vorbis_lsp_to_curve@32` resolves to the owner on both sides). Plant = the new owner object: +6 as stated (9 -> 15).
- Census: no self is respelled, so there is no old spelling. New spelling (R508-2, ref_scan over the six unit symbols, unit rows
  excluded; evidence/REFS.tsv): `_vorbis_ftoi@8` in the three vorbisfile objects (their statics), `@vorbis_invsq2explook@4` in
  0x00CA3EF0, `@vorbis_lsp_to_curve@32` in 0x00CA36E0 / 0x00CA39C0, the three other lookup names NONE: all in the link set.
- Tracker dry run (same tree after HP17, ns511, catalog lines first; batches/L1/evidence/trkcmp_L1.txt and a full rec diff): 0 status
  changes, 0 changed recs, 0 new splits. Expected and met: nothing moves (all five selves were already one-spelling; 0x00CA3B10 stays
  agree_unverified `_vorbis_ftoi@8`, as does 0x00CA4570). What L1 closes is HOLDS.tsv's 0x00CA3B10 line (NF509 item 4 / R509-1 route a)
  and four HEAD link duplicates.
- lint499: OK (accept 5, table 0); origcheck506: 0 stale (after HP17). Departures (RHP4-7, as before): census compiles (no lock)
  without a separate precheck.

## Ready to land / coordinator checks
- Ready: P6 (1 row, 0x0049E740). L1 (5 rows, owner 0x00CA4570 + thin 0x00CA3B10 / 0x00CA3E50 / 0x00CA3EA0 / 0x00CA3F00) on rulings
  R511-6 (owner purity genuine -> retail_asm) and R511-7 (retire the 0x00CA3B10 row driver; R510-2's third condition, "purity grades
  the rows as at HEAD", is not met because of R511-6). Landing L1 without retiring or rewriting that driver is expected to break its
  `vc71-row-dual` step (expected, not compiled).
- Tracker moves: 0 and 0 (agree_pdb stays 31,903 on today's tree).
- Coordinator checks: the P6 DATUM_WITNESSES hash (recomputed with ns511.row_sha1 through the overlay: equal to the raw sha1 in the
  line); purity over L1 (batches/L1/evidence/PURITY.txt); portable_twins_check HEAD v new (should differ by the retired driver's step
  only); s_unit_check expected 245 checked, 0 failed (244 + the L1 unit; batches/L1/evidence/sunit/).
- Final staleness check after HP18 (origcheck506 + head/payload.json v repo): see the last line below.
- Final staleness check (after the advisor review): origcheck506 P6 / L1 0 stale; both head/payload.json files equal the repo row and test texts.
