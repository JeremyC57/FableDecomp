# C24 (wfr3 closure pool, porter W3C24): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C24` exists. land_check pre passes the batch screen and stops at holds on the missing claim line, as for
   C17 / C19 / C21 / C23 (batches/C24/evidence/land_check_shape.txt). The whole-folder screen (--handback) passes; it was run after work/ was emptied.
2. Two batch rows sit in T3 column 2: 0x00936070 (line 3158 rename2, answered: `close`) and 0x00433670 (line 1051 nf311 note column,
   answered: `close`; line 755 nf303, 0x00433670's own split as a callee target, NOT answered: `keep`, RULINGS_NEEDED C24-R1, the
   C06-R4 shape). Lines 504 / 756 (targets 0x006A8A80 / 0x0052E580 in column 2) are answered: `close`. Lines 543 / 1119 name unchanged
   relocation targets: `keep`. Line numbers are those of T3_PORT_QUEUE.tsv at 08:06 UTC (the file moved by two lines during the run).
3. Self changes (old != new in RESULTS.tsv, SELF_SYMBOLS.tsv carries the new lines):
   - 0x009FCD40 made-up ?ForwardToVolumeLevel@CVolumeTexture@@QAEXKPAX@Z -> FableWin ?Swizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z
     (C06-F7 done): catalog relabel `009fcd40 CVolumeTexture Swizzle` (relabel.tsv; the tracker spec applied it as a catalog line).
   - 0x00433670 made-up free ?CUIDef_Alloc@@YAPAUCUIDef@@XZ -> PDB ?Alloc@CUIDef@NUISystem@@SIPAVCDefClassBase@@XZ (Ego_r + FableWin,
     the spelling 0x0044C72B binds). Catalog name is already NUISystem::CUIDef::Alloc: no relabel.
   - 0x00936070: stand-in template instance on CThingSearchToolsMethods with UCThingFilter_OnFire -> the same with VCThingFilter_IsOnFire
     (still a stand-in self, same spelling count, status split_unknown unchanged).
   - 0x00531BA0: self unchanged; its `// Leaf:` line was the bare `AddPositionChild` and now spells the full self.
4. descriptive_names.tsv has no line for any of the four rows (grep), so nothing to retire there; 0x00936070's new self is a stand-in in no
   PDB set and gets no DESCRIPTIVE line (RULINGS_NEEDED C24-R2). wfr3/NEXT_ITEMS.tsv line C06-PULLED lists "0x009FCD40 -> CVolumeTexture::Swizzle":
   this batch is that item (FOLLOWUPS C24-F8).
5. Final re-scan at 08:14 UTC: same seven T3 lines, no other lock / open claim / HEADER_QUEUE line on the four rows, orig/ and
   head/payload.json equal the repo, reloc_bindings.tsv unchanged since the apply_table dry run.

## Result
- 28 units, every one probed or read (VERDICTS.tsv): **4 ported** (u2, u12, u13, u28), 3 header_lane (u3, u16, u23), 21 held, 0 not_naming.
- One land_scripted run dir `batches/C24/`, 4 rows, each its own unit: 0x009FCD40 (u28), 0x00433670 (u12), 0x00936070 (u2), 0x00531BA0 (u13).
- Tracker dry run (base and new in one session, both REPO_STABLE 30387ddd...; spec carries TABLE / HAND via apply_tables and the catalog
  relabel; evidence/trkdiff_C24.txt, trk_stable.txt): exactly the five moves of EXPECTED_MOVES.tsv, written first
  (evidence/expected_written_before_run.txt): 0x00A67440 / 0x0062FE60 / 0x006A8A80 / 0x0052E580 split_fixable -> agree_pdb, 0x009FCD40
  agree_unverified -> agree_pdb. Non-move changes, both predicted: 0x00433670 split_fixable 3 -> 2 spellings; 0x00936070 self respelled,
  split_unknown 3 -> 3. 0 new splits. Counts at that base: agree_pdb 33,001 -> 33,006; split_fixable 3,550 -> 3,546; agree_unverified 3,596 -> 3,595.

## Routes
- u28, 0x009FCD40: the landed twin 0x00A69550's text with Swizzle for Unswizzle (same five defines, inline definition of the header's
  CVolumeTexture::Swizzle, member-address harness in an anonymous namespace; a regular definition would clash with 0x00A68910's pick-any
  copy). PDB check: ?Swizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z is in fablewin_pdb_names.tsv; ?Swizzle@CVolume@@QAEXAAVCVolumeLockedBox@@@Z
  in Ego_r and FableWin.
- u12, 0x00433670: engine/NUISystem_CUIDef.h retail branch with the define set of the landed ctor row 0x0062FE60 (CCHARSTRING, CDEFSTRINGTABLE,
  DEF_CLASS_BASE, C2DVECTOR, C2DBOXF, CUIDEF) plus FABLE_RETAIL_CUIDEF_ALLOC (declaration of the static allocator).
- u2, 0x00936070: CThingFilter_IsOnFire has no engine header: R522-7 / C03-2 rename of the row's own stand-in class (struct -> class with
  `public:`, the PDB class key V per pdb_class_keys.tsv); nothing else in the row changes.
- u13, 0x00531BA0: engine/C2DVector.h retail branch (pack 1; X +0, Y +4, sizeof 8 unchanged: laymove SAME_OFFSET) and the declaration-only
  ConvertVector; the four call sites spell NUISystem's CUIScreenUnitConverter::ConvertVector. The C2DVector pick-any copies keep NOADDR
  (operator*= / += now return const&, as the engine header spells them).

## Gates (batches/C24/evidence; every row took the full gates)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS for all four rows on both sides (evidence/vland/; probe logs evidence/probes/).
- Strict (r449d, evidence/strict/): 0x009FCD40 HEADER_POLICY -> RELOCATION_MATCH, 0x00531BA0 HEADER_POLICY -> RELOCATION_MATCH, 0x00433670 RELOCATION_MATCH
  both, 0x00936070 HEADER_POLICY both (row-local owner models unchanged, DEBT C24-D3): not worse anywhere.
- objcmp: leaves RAW_EQUAL 63/63, 27/27, 135/135, 682/682, relocation offsets equal, `.drectve` equal on all four; each Leaf is a symbol its
  new object defines (exact match, SUMMARY.txt).
- name_gate HEAD -> new: 0x009FCD40 FAIL(5) -> PASS, 0x00433670 FAIL(3) -> PASS, 0x00936070 FAIL(14) -> FAIL(13), 0x00531BA0 FAIL(8) -> FAIL(5).
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on every new object (pk/): 0x00433670 no copies; 0x009FCD40 ??1CVolume / ??_GCVolume EQ at 0x009FCCF0 / 0x009FCD10 (HEAD has
  them too) and the TU-unique strong harness NOADDR; 0x00936070 reach-only NEQ ?IsIncludedInThingScans@CThing@@QBE_NXZ (0x0048BC40, leafref n /
  reach n) on BOTH sides (debt C24-D3), the renamed CFilter_Bind2 operator() copy NOADDR n/n; 0x00531BA0 the HEAD strong same-TU stand-in
  ?insert_unique@CComponentSet@NUISystem@@ NEQ at 0x00535240 (strong, leafref y) on BOTH sides, unchanged text (debt C24-D2), C2DVector
  pick-any copies NOADDR n/n. vt/dtor definitions equal HEAD v new on every row (syms/).
- Definer link (expected counts written first, link_C24_expected.txt): C24 0 / 0, C24def 0 / 0 with the HEAD objects of the definers
  0x00A67440, 0x0062FE60, 0x006A8A80, 0x0052E580, of 0x00A68910 (the pick-any CVolumeTexture::Swizzle copy: no duplicate) and of 0x0044C72B
  (its ?Alloc@CUIDef@NUISystem@@ reference resolves against the new 0x00433670 and is unresolved at HEAD); C24plant 1 / 1. All as stated.
- Callee pairs: differential (callee/*_diff.txt) exactly the one target pair per row; absolute (rederive.tsv) four stand-in lines GONE, two PDB
  pairs untabled (adds), two tabled under other witnesses (0x009FD9B0, 0x0052EEC0: NF517, no add).
- Layout: laymove r3 (layout/laymove.tsv): CVolume m_pVolume -> PD3DVolume +4, sizeof 8; CUIDef -> NUISystem::CUIDef sizeof 552;
  CThingFilter_OnFire -> CThingFilter_IsOnFire sizeof 1; C2DVector X 0 / Y 4 / sizeof 8; CComponent RelativeParentPosition 256,
  PPositionParent 280, sizeof 308: all SAME_OFFSET.
- Old-spelling census (census/oldspelling_census.txt, every landed source, header and test): none of the four deleted pairs is emitted by
  another landed object (0x0052FFD0 names ConvertToScreen in a comment only; the global CUIDef models elsewhere declare no called default
  ctor; the CThingFilter_OnFire operator() hits are self-contained tests). So 4 deletes + 2 adds, no rewitness; HAND_TABLE_CHANGES.tsv is header only.
- apply_table --dry on a sandbox copy cmp-equal to the repo table: delete 4, add 2, misses 0, multi-target 21 -> 21.
- Hash-keyed lists (hash_lists.txt): no row address or row_sha1 in datum_witnesses / einit_anchors / einit_thunks; no landed file names a batch source.
- T3 (T3_SCAN_full.txt: rows and every relocation target, every column, with and without 0x): lines 504, 543, 755, 756, 1051, 1119, 3158 (T3_PULL.tsv).
- Staleness: orig/ and head/payload.json equal the repo sources (checked 08:09 UTC); the repo stamp was stable across the tracker run.
- Tests: none edited (DEBT C24-D1, R-WFB1-TEST).

## Process notes
- Tools are C23's, copied with the folder name changed (tools/); added link24.sh. Probes: one each, all four RELOCATION_MATCH first time.
- LANDING_IN_PROGRESS never existed during the run; it was checked before every lock, orig copy, probe, vland, HEAD-object compile, link
  and tracker step.
- At most two compile jobs at a time (the two probe chains); the tracker run is not a compile.
- Locks (LOCKS.txt): 0x009FCD40, 0x00433670, 0x00936070, 0x00531BA0 taken before their drafts and released at the end.
- No rm, sleep, kill, git, or writes outside this folder. Two slips, both inside this folder and harmless, reported here: a stray
  `cp VERDICTS.tsv /dev/null` (a no-op copy into the null device) against the digest's "never name /dev/null" rule, and one `rmdir` of
  the empty batches/C24/tests directory immediately recreated with mkdir (it holds no edited test).
- Compile dirs, objects, sandboxes and the tracker dumps were removed with clean.py at the end; at most one tracker dump existed at a time.
