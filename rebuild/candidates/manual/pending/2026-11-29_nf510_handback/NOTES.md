# NF510 hand-back notes (2026-11-29)

## Item 1: batch P5 (0x013CAA28's last three g_pDriveManager binders, P4 form) -- ACCEPT 3 rows, landing-ready
- Rows 0x00407040 CUserProfileManager::DeleteProfile, 0x004A05C0 CWorld::SaveGameState, 0x004A2D70 CWorld::LoadHeroStateInternal:
  the stand-in struct CDriveManagerPointer + `extern g_pDriveManager` go; `#include "engine/CTBaseSingletonNoDefaultAlloc.h"` and
  `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get().<call>(...)`. Selves unchanged; 0x00407040's partial Leaf `DeleteProfile` completed
  from the rec dump (`?DeleteProfile@CUserProfileManager@@QAEXABVCWideString@@@Z`, R507-4). One unit (key 00407040).
- 0x004A05C0's test links the row object (its self-contained link fails at HEAD too), so it gets the R490-3 edit: it defines the datum
  under the PDB mangled name (a test-only local model of the two templates). The other two tests are self-contained copies (unchanged).
- Definer link (RHP8-6), stated BEFORE the run (R504-8): planted copy = the new 00407040 object; its strong non-COMDAT external
  definitions are exactly `?DeleteProfile@CUserProfileManager@@QAEXABVCWideString@@@Z`, so the plant adds exactly +1 duplicate;
  HEAD v new expected 0 -> 0 over HEAD.
- **Brief expectation does not hold:** 0x013CAA28 cannot reach agree_pdb with these three rows. A third spelling,
  `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A`, is bound by 0x009A60D0 (CSystemManager::Uninitialise, S4 sub-shape,
  "not yours"; reloc_bindings line witness 009a60d0). Expected move: 0x013CAA28 narrows 3 -> 2 spellings, stays split_fixable.
- **Coordinator ruling received mid-run:** RHP15-1 / R509-2 (one-set `one-source:<pdb>` descriptive lines) are suspended pending the
  owner: no such DESCRIPTIVE lines are added by this hand-back; a dry run that would read agree_descriptive with one reads agree_pdb.
- Gates (all on today's tree): precheck clang PASS for the 3 new rows, the edited 004a05c0 test and the 2 unchanged tests except the
  004a2d70 test (clang "explicit specialization after instantiation", not a toolchain header): VC7.1 cl /Zs ZS_OK (RHP7-2: it grades
  PASS at HEAD in vland). vland HEAD = new RELOCATION_MATCH PASS x3 (first new run: 004a05c0 LINK_FAIL, its test links the row object
  and had no PClass definition; fixed by the R490-3 test edit). Strict (r449d) HEADER_POLICY both sides x3 (row-local stand-ins:
  RHP6-1 debt, unchanged). objgate NOT_EQ only by the P4 form: dropped `??CCDriveManagerPointer@@QBEPAVCDriveManager@@XZ` (not a PDB
  name), added NOADDR pick-any `??D?$CCountedPointer@VCDriveManager@@@@QBEAAVCDriveManager@@XZ` and
  `?Get@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@SIAAVCDriveManager@@XZ` (FableWin names; RHP1-3 / RHP3-4 / RHP7-3, as P4).
  Leaf RAW_EQUAL x3 under the datum rename; clang layout SAME x3 (CUserProfileManager 1, CWorld 12 / 408). name_gate NO_WORSE x3.
  pk_all `--leaf` (each `# leaf` line names the row's self): 0 NEQ on both sides; the added copies NOADDR, not leaf-referenced.
  Callee differential + absolute PASS x3 (reloc_identity, data included: each new leaf binds PClass at 0x013CAA28), ??_7 / ??_G
  definers PASS with the planted control FLAGS x3. xrcheck 3/3 OK.
- Definer link (18 objects: the 3 rows + 15 census objects of every row naming the singleton / CCountedPointer<CDriveManager> /
  CDriveManager.h, no overlap with my rows): duplicates HEAD 0 -> new 0; planted copy 1 (+1, as stated; the DeleteProfile LNK4006, not
  vacuous). The only link diff is GONE_UNRESOLVED `?g_pDriveManager@@3UCDriveManagerPointer@@A`; PClass resolves to 01224160.obj.
- Census: old spelling: no row text and no census object binds `?g_pDriveManager@@3UCDriveManagerPointer@@A` after the unit (tests that
  define a local g_pDriveManager are self-contained test copies, not witnesses). New spelling (the datum, R508-2): the 16 text namers
  compiled (tcensus), all in the definer link.
- Table: `?g_pDriveManager@@3UCDriveManagerPointer@@A -> 013caa28` (witness 0x00407040, in the run): rgate GONE -> TABLE_CHANGES
  `delete`; the other 7 lines the rows witness REPRODUCED. Three DATUM_WITNESSES lines (raw sha1 of each new row; no compiled include).
  SELF_SYMBOLS: 0x00407040's line replaced (leaf_given DeleteProfile -> full). No T3 line and no hash-keyed list names the rows.
- Tracker dry run (same tree, ns510, catalog lines first; tracker/compare/trkcmp_P5.txt): 0 status changes, 0 new splits; the only
  changed rec is 0x013CAA28, split_fixable 3 -> 2 spellings (PClass, and 0x009A60D0's g_DriveManager). It does not close (see above).
- Finding (F510-1): 0x0049E740 CWorld::DeleteCheckPointSave also binds `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A`
  (UND in its census object; `extern CCountedPointer<CDriveManager> g_DriveManager`, `g_DriveManager->DeleteFileW`), a witness
  reloc_bindings never recorded (R495-2 / R501-1). Closing the datum needs 0x009A60D0 (S4, header lane) and 0x0049E740 (P4 form).

## Item 2: 0x009D5EB0 ctor port (D8S is at HEAD: the two D8S rows equal the NF509 batch rows) -- C3 ACCEPT 3 rows (ruling R510-1); C2 not landable
- Attempt C2 (plain row port onto the D8S class model, ctor body `InitializeCriticalSection(&CriticalSection)`, Banks' inline ctor
  zeroing): vland HEAD = new RELOCATION_MATCH PASS, leaf RAW_EQUAL, strict HEADER_POLICY both sides, callee diff/abs PASS. But:
  - the ctor TU now emits a pick-any `??_GCLoadingMemoryFailureHandler@@UAEPAXI@Z` that is pk **NEQ** at 0x009D8140 (30 B: it calls
    the out-of-line ~X; retail's 63 B inlines ~X), so R507-2's "each added ??_G copy pk EQ at its slot-0 address" fails (not leaf
    referenced, but a pick-any the final link may choose over D8S's EQ copy);
  - name_gate WORSE 2 -> 4 (local CRetailArray / SCriticalSection, CFailedAllocationHandler SHARED_HEADER_AVAILABLE).
- Evidence for the retail TU: Ego_r object list puts ??0 (00b29f80), ~X (00b29fb0), HandleFailedAllocation (00b2a000) and ??_G
  (00b2ac80) all in `lib_bank_file_async.obj`: retail has one ??_G, in the ctor+dtor TU.

## Item 3: batch F3V (the vorbisfile half of vorbis_ftoi) -- ACCEPT 3 rows + 2 tool patches, landing-ready (rulings R510-2, R510-5)
- R509-1 link gate, stated BEFORE the run: sets = the five lsp.c-side census objects (0x00CA3B10 vorbis_ftoi, the three lookup rows
  0x00CA3E50 / 0x00CA3EA0 / 0x00CA3F00, 0x00CA4570) + the HEAD (resp. new) 0x00C8BB20 and 0x00C8BEE0 objects (one object per TU: the
  thin 0x00C89BE0 object equals the new owner object, so it is not linked twice). External definers of `_vorbis_ftoi@8`: HEAD 4
  (00ca3b10, 00ca4570, 00c8bb20, 00c8bee0) -> new 2 (00ca3b10, 00ca4570); the three lookup rows' UND `_vorbis_ftoi@8` resolves on both
  sides; duplicates new <= HEAD (expected HEAD - 2: the two vorbisfile LNK4006 lines for `_vorbis_ftoi@8` go). Planted copy = the new
  00c8bb20 object: its strong non-COMDAT external definitions are 8 (strongdefs505), so the plant adds exactly +8.
- Edits: 0x00C8BB20 and 0x00C8BEE0: `extern "C" __declspec(noinline) int __stdcall vorbis_ftoi` -> `static __declspec(noinline) int
  __stdcall vorbis_ftoi` (both already inside the TU's `extern "C" { }` block, beside the other vorbisfile statics such as `_get_data`).
  0x00C89BE0: F3's thin row (Leaf `_vorbis_ftoi@8`, includes the owner 0x00C8BB20), catalog FtoL -> vorbis_ftoi, CompilerFlags = the
  owner's `/O2 /Oy /W3 /GS`, Module libvorbis (CATALOG.tsv / CATALOG_FIELDS.tsv); the `_FtoL@8` descriptive line is REPLACED by the
  vendor-source line (best-evidence:vendor-source-libvorbis-1.0.1; not a one-source:<pdb> line, so the suspension does not apply).
- First run void (advisor catch): the thin row graded without the owner's /GS (no CompilerFlags in the catalog yet), so its object was
  not the owner's (ov_raw_seek 753 B v 800). tools/runpair510.sh applies the batch CATALOG_FIELDS to the NEW payload; rerun clean.
- Gates (rerun): vland HEAD = new: 00c8bb20 / 00c8bee0 RELOCATION_MATCH PASS, 00c89be0 MATCH PASS (HEAD the FtoL row, new the thin
  row); strict-leaf vland (LANDVERIFY_STRICT_LEAF=1) the thin row MATCH PASS at `_vorbis_ftoi@8`. Strict: owners HEADER_POLICY both
  sides (HEAD debt), thin MATCH both. Leaf RAW_EQUAL x3. name_gate NO_WORSE x3. pk_all `--leaf` (each `# leaf` names the row's self;
  pkgate438 now resolves a static Leaf): 0 NEQ on all six objects; owners 22 -> 21 copies (vorbis_ftoi is static now, not a pick-any
  copy), thin 0 -> 21 copies, all EQ / NOADDR. Callee differential + absolute PASS x3; definers PASS, control FLAGS x3.
- Objgate (R503-1 form: a storage-class respell): objsec356 HEAD v new of each owner with the vorbis_ftoi section as the leaf:
  data / relocations / characteristics equal, every other section OTHER_SAME, `.drectve` equal; the only symbol delta is the external
  DEF `_vorbis_ftoi@8` going (now storage class 3, same section, same size 15). gate505 reads NOT_EQ only because it keys a COMDAT by
  its first EXTERNAL symbol (the now-static section re-keys as ASSOC). Thin new v owner new: OTHER_SAME, symdelta 0.
- R509-1 link gate (stated above, before the run): duplicates HEAD 14 -> new 12 (exactly the two vorbisfile `_vorbis_ftoi@8` LNK4006
  lines gone; the 00ca4570-v-00ca3b10 `_vorbis_ftoi@8` and three lookup-body duplicates are HEAD's, unchanged); no unresolved symbol on
  either side, so the three lookup rows still resolve `_vorbis_ftoi@8` (to 00ca3b10, the LNK4006 "already defined in 00ca3b10.obj");
  plant +8 as stated (12 -> 20). link377's "DEFINED in 00c8bee0.obj" line on the new side is the map's static-symbol entry.
- Census: old `_FtoL@8`: NONE (ref_scan). New `_vorbis_ftoi@8`: the five lsp.c-side rows (compiled; all in the link gate).
  `rebuild/tests/portable/rows/00c89be0_FtoL_driver.cpp` includes the 0x00C89BE0 row and calls FtoL: it cannot build against the
  thin row (no FtoL, and the owner TU's vorbisfile callees are unresolved in a driver link): ruling R510-2.
- s_unit_check `extern "C" { }` read fix (tools/PATCHES/s_unit_check_externc_block.patch; tools/sunit510.py = the same + overlay):
  repo tree stock v patched: identical output (243 units, 0 failed). F3V overlay + catalog fields + `--objdir work/wd_F3Vn`: stock
  FAILs the new unit (both C-name leaves "not a full symbol"), patched OK (244 units, 0 failed, both members DEF ok). Controls (patched,
  planted owners): vorbis_ftoi defined OUTSIDE any extern "C" block -> FAIL; the name only in comments (definition renamed) -> FAIL. The
  block read is on comment-stripped code and needs a declarator (`T __stdcall name(`), so a call inside the block does not count.

## Item 2 (cont.): route C3 (advisor decision) -- the ctor joins the D8S Option S unit
- C2 is not landable (above). Route C3: the ctor body is written in the D8S owner 0x009D5EE0, before the destructor (retail address
  order; the class model gains `CLoadingMemoryFailureHandler();`, CRetailArray's inline zeroing ctor and the InitializeCriticalSection
  import), and 0x009D5EB0 becomes the unit's second thin row (Leaf ??0..., self unchanged). 0x009D8140's text is unchanged, but its
  object and row_sha1 change (it includes the owner): it is in the run and regraded.
- Results: vland HEAD = new RELOCATION_MATCH PASS x3; strict-leaf RELOCATION_MATCH PASS x3 (each thin row at its own Leaf); strict:
  owner HEADER_POLICY both sides (D8S's debt), the two thin rows PASS both sides; leaf RAW_EQUAL x3; name_gate NO_WORSE (ctor 2 -> 0,
  owner 5 -> 5, ??_G 2 -> 2). pk_all `--leaf`: 0 NEQ; the owner object now carries ??0 EQ at 0x009D5EB0, ??_GCLoadingMemoryFailureHandler
  EQ at 0x009D8140 (63 B, ~X inlined), ??_GCFailedAllocationHandler EQ at 0x009D5140; the rest NOADDR inline COMDATs (not leaf-referenced).
- Probe (vt508): HEAD 0x009D5EB0 object v the new thin object: `??_7CLoadingMemoryFailureHandler@@6B@` [?v00 DIFF, MISSING] ->
  [??_G RETAIL, HandleFailedAllocation RETAIL], `??_7CFailedAllocationHandler@@6B@` absent -> [??_G RETAIL, __purecall RETAIL]:
  ALL_RETAIL. Owner HEAD v new: ALL_RETAIL both (unchanged). Control (owner with the slot-1 override dropped, batch C3ctl): slot 1
  turns `__purecall` DIFF, NOT_RETAIL.
- Note: chainD8S exports FABLE_HDR_OVERLAY for the HEAD compile too, so its HEAD 0x009D8140 object included the NEW owner (gate505's
  009d8140 ALL_EQ is that artefact; the same holds for NF509's D8S HEAD thin object). The true HEAD 0x009D8140 object is recompiled
  without the overlay in the census (tc_dlC3) and used for the definer link's HEAD side.
- C3 definer link, stated BEFORE the run: HEAD set = HEAD 0x009D5EB0 object + HEAD owner 0x009D5EE0 object (0x009D8140 is the same TU:
  its true HEAD object is section-equal to the HEAD owner, OTHER_SAME symdelta 0) + the 51 landed rows outside the unit whose text names
  CLoadingMemoryFailureHandler / CFailedAllocationHandler (NF509's 52-row D8S set less 0x009D5EB0, recompiled at today's HEAD, incl.
  0x009D5F10 slot 1); new set = the new owner object (both thin objects are section-equal to it) + the same 51. Expected: duplicates new
  <= HEAD (D8S's three named HEAD duplicates CResource / CResourceList / CEngineSurfaceCompositionManager, nothing new); HEAD's
  unresolved stand-in `?v00@CLoadingMemoryFailureHandler@@UAEXXZ` goes. Planted copy = the new owner object: strong external definitions
  2 (??0 and ??1 CLoadingMemoryFailureHandler), so the plant adds exactly +2.
- C3 definer link result: duplicates HEAD 3 -> new 3 (the same three named D8S HEAD duplicates; 0 over HEAD); `GONE_UNRESOLVED
  ?v00@CLoadingMemoryFailureHandler@@UAEXXZ` (the ctor's stand-in slot); `?v00@CFailedAllocationHandler@@UAEXXZ` stays unresolved
  (2 other rows' stand-in base models, HEAD debt, unchanged); plant +2 as stated (3 -> 5, both planted_copy LNK4006 lines).
- True-HEAD 0x009D8140 v new: ??_G leaf data / relocations / characteristics equal, `.drectve` equal, the delta exactly the three added
  COMDATs (??0 CLoadingMemoryFailureHandler 34 B, the two inline ctors) + UND InitializeCriticalSection; pk_all `--leaf` on the true HEAD
  object 0 NEQ. Both new thin objects are section-equal to the new owner (OTHER_SAME, symdelta 0).
- C3 tracker dry run (same tree, ns510; tracker/compare/trkcmp_C3_B.txt): 0 status changes, 0 new splits. As expected: 0x009D5EB0
  stays split_fixable (0x00B3B240 binds `??0CPoolAllocator@@QAE@XZ` there: T3 nf334, pulled for the run and restored unchanged,
  T3_PULL.tsv); 0x009D5EE0 / 0x009D8140 stay agree_pdb. What C3 closes is DEBT_BY_CLASS's 0x009D5EB0 vtable_definers_not_switched line
  (R509-3 / RHP8-4): the class's only emitted tables are now retail. Layout (R484-1, tools/lay510.sh, a direct clang dump; layout505 cannot
  dump a destructor self): owner HEAD v new SAME (CFailedAllocationHandler 4; CLoadingMemoryFailureHandler 40: base 0, Banks +4,
  CriticalSection +0x10); the ctor's HEAD model (stand-in m_state +4, sizeof 40) gives way to the PDB-named fields at the same offsets.
  Table lines the ctor witnesses (`??_7CLoadingMemoryFailureHandler@@6B@` -> 0129b8c4, `__imp__InitializeCriticalSection@4` -> 0143fee4)
  REPRODUCED from the new (owner-TU) object. No hash-keyed list names the three rows. No descriptive line (??0 is Ego_r-only; the
  one-set lines are suspended, and the self is unchanged anyway). Precheck: clang PASS for every unit text (thin rows through the
  overlay); census row 0x009D6420 fails clang outside toolchain headers and was compiled in the census only (RHP4-7 departure, as NF509).

## Item 2b: destructor prescreen (PRESCREEN_DTOR.tsv, tools/dtorpre510.py; file reads only, no generation)
- 46 rows: every landed row whose tracker self is a non-virtual `??1X@@QAE@XZ` where X has its own RTTI vftable or a `UAE` PDB spelling,
  plus the named DT / excluded rows (0x00A24F30, 0x00A752F0, 0x009D5EE0, 0x00C4F220, 0x00C3CB30, 0x00A24930, 0x00AF5900, 0x00C5D790).
  Columns: sub-shape (D-e / missing-slots (R508-3) / other), retail slots v local virtuals, the class's ??_G rows, the old-??1 namers,
  the stand-in ??_7 emitters, the header that declares the class (a header-lane unit). Sorted by blockers (namers + emitters + header +
  missing-slots). Text census only (F510-5). Fewest blockers: CLoadingMemoryFailureHandler (done: D8S + C3), then
  CAIFilter_ShouldStillBeWorkingInWarehouse (header), CPhysicsMeshInfo 0x00A24F30 (missing slots 4 v 1, no header, 0 text namers; but
  NF507 compiled 9 outside namers of the old ??1: the text census undercounts calls through inline dtors), CMeshBankStateBlock (header).
  The 0121xxxx rows are atexit thunks whose self is a class ??1 (other shape). CModeStandBase (52 namers) is last.

## F3V tracker compares (tracker/compare/trkcmp_F3V_*.txt; A = tree, ns510; catalog lines first)
- With the batch as handed back (vendor-source descriptive line replacing `_FtoL@8`):
  - B (rows, no rule): exactly 0x00C89BE0 split_unknown -> agree_descriptive, 0 new splits;
  - C (rows + rule + file_statics line): the same, B == C, because an agree_descriptive self is outside the shared-name count;
  - D (rule + line, no rows): 0 moves;
  - E (rows + rule + wrong-hash line): = B;
  - F (C + a planted non-listed shared name, 0x00C8BEE0's Leaf set to `@ov_read@28`): 0x00C8BB20 and 0x00C8BEE0 -> standin (stays split).
- Without any descriptive line at 0x00C89BE0 (what the rule is for):
  - B2 (rows, no rule): 0x00C89BE0 AND 0x00CA3B10 -> standin (shared name, 2 addresses), so 0x00CA3B10 is a new split;
  - C2 (rows + rule): exactly 0x00C89BE0 split_unknown -> agree_unverified, 0x00CA3B10 unchanged;
  - E2 (rows + rule + wrong hash): = B2 (line ignored);
  - P2 (C2 + the planted non-listed name): the plant stays split.
- Expected moves at landing (with the descriptive line): 0x00C89BE0 split_unknown -> agree_descriptive; nothing else (ruling R510-5).
- The rule (tools/PATCHES/naming_status_file_statics.patch; tracker/filestatic510.py applies the same edit): rebuild/oracles/file_statics.tsv
  (FILE_STATICS.tsv: target, symbol, row, row_sha1 of the thin row = sha1 of the thin text + the owner text, R503-6, note); a line is
  admitted only when its row is the catalog row at the target, the tracker self there is the symbol and the hash matches; an admitted
  pair is left out of the shared-name count. Lint: OK apart from R507-1's "self unit is" (RULINGS R510-4). origcheck: 0 stale.

## Tree movement / coordinator messages
- HP16 (2a0dcbfe88: CTCPhysicsBase.h, CPlayerGui.h, NPlayerGui_CDrawGuildSeal.h add-only HP16_DECLS opt-ins): none of my nine unit
  texts includes them (clang -H); the C3 and F3V census objects were compiled after the change; P5's 16 census objects were compiled
  before it, and 0x004A5A40 includes CPlayerGui.h, but the new blocks are opt-ins it does not define (add-only), so its preprocessed text
  is unchanged. origcheck 0 stale in P5 / F3V / C3 at hand-back. No HP16 / HP17 lock touched.
- The one-set descriptive-line suspension: no such line in this hand-back.
- P5 linkgate's FAIL line (3 rows + 0 definers: NEW_UNRESOLVED 1) is the datum `?PClass@...` itself, which none of the three rows
  defines (its definer is the initializer TU 0x01224160); the definer link (18 objects) resolves it and is the gate. F3V's linkgate
  9 -> 16 duplicates links the owner and its thin row (one TU) together; the R509-1 link (one object per TU) is the gate.

## Final checks (after the advisor's second review)
- C3 s_unit_check (tools/sunit510.py with the three C3 texts overlaid, repo catalog; objects cleaned, so no --objdir): 243 units,
  0 failed; `OK owner 009d5ee0 members 009d5eb0 009d8140`, the ctor explicit (text order ctor before dtor = retail order), the ??_G
  implicit (its DEF in the unit object is the pk row: ??_GCLoadingMemoryFailureHandler EQ at 0x009D8140 in the new owner object).
- C3 new-name check (R499-3b): the owner gains three inline COMDATs: `??0CFailedAllocationHandler@@QAE@XZ` (FableWin name) and two
  NON-PDB names, `??0?$CRetailArray@PAVCBankFileAsync@@@@QAE@XZ` (new) beside D8S's `??1?$CRetailArray@PAVCBankFileAsync@@@@QAE@XZ`
  (HEAD already carries it: D8S's local CArray model). Both NOADDR, not leaf-referenced, byte-irrelevant (inlined at every use). Booked
  as debt by class (CLoadingMemoryFailureHandler: the local CRetailArray model stands for Ego_r's CArray<CBankFileAsync*>; the
  engine/CArray.h port is the fix): ruling R510-6. No compile round was spent spelling it away.
- F3V link377 "DEFINED _vorbis_ftoi@8 in 00c8bee0.obj" (new side): link377.py's map parse (lines 32-36) takes every `seg:offset
  symbol ... object` line of the map, publics and the later "Static symbols" section alike, into one dict, so the last line wins: on the
  new side that is 00c8bee0.obj's static copy; on HEAD it is a public line. The external resolution is the LNK4006 text ("already
  defined in 00ca3b10.obj") and the empty unresolved list. The map was deleted by the tool, so this reading is inferred from the parser,
  not from the map itself: coordinator check.
- Prescreen re-ranked (tools/dtorpre510b.py): upper-bound text namers (`~X` anywhere outside the class's own rows), upper-bound
  emitters (a polymorphic body of X, or `X::X(` / `X::~X(` defined), NF507's compiled old-??1 count where it exists (CPhysicsMeshInfo
  9); 009d5ee0 dropped (landed), atexit-thunk rows flagged. First picks: CAIFilter_ShouldStillBeWorkingInWarehouse (header lane),
  CContainmentVolume 0x00A752F0 (header lane, missing slots, 0 compiled namers), then the CAIStateGroup / CTC header classes.
