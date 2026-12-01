# NF571 notes (2026-12-01)

Tree: the coordinator's last notice was bf1dcff62c (base `lh38a/post_trk/trk/after.json`, agree_pdb 32,685); one more landing marker
came and went (~09:08Z, reloc_bindings.tsv changed) with no notice, so every check below was re-run after it. One run dir, `batches/N571`
(12 rows, 4 stages P1 / P3 / P4 / P5 merged; per-stage gate evidence under `batches/N571/evidence/<stage>/`). orig/ and
head/payload.json equal the repo sources and tests (cmp, 12/12 after the last marker). runpair481 on N571 as one run dir at that tree:
12/12 RELOCATION_MATCH PASS both sides (evidence/vland_N571{h,n}.log). Dry run (tracker/trkdiff_N571.txt, SAME_INPUTS as the sandbox
base re-run, whose statuses equal the coordinator base): agree_pdb 32,685 -> 32,698 = the 13 stated function moves; the datum
0x013B879C goes agree_descriptive -> split_fixable (3 spellings) because R495-2 HAND add lines record its two untabled readers
(0x0044C6B0 / 0x0044C6B6, 0x01228BA2; F571-8). Without those lines it read agree_pdb.

## Verdicts: 20 of 20 pool rows (VERDICTS.tsv): ported 11, header_lane 4, held 5
- ported 11 (N571; 0x0044C030 and 0x0044C71F ready pending RN571-4, the layout DIFF lines on HEAD stub records): 0x00434A00, 0x00434F60, 0x00416C8A, 0x00405350, 0x00438310 (no move; RN571-2), 0x00456903, 0x004550AC (table-only),
  0x00408900, 0x00409140 (+ census row 0x00409090 in its unit), 0x0044C030 (Option S thin row on 0x0044A140), 0x0044C71F
  (identity CGameDefinitionManager::Set; catalog relabel; new test in tests/).
- header_lane 4, each with an overlay probe that reads RELOCATION_MATCH: 0x00407040 (F571-2), 0x004554AA (F571-5), 0x0040BB30
  (F571-3), 0x0045C614 (F571-6).
- held 5: 0x009B6EB0 (R502-2 leaf-referenced NEQ same-TU copies), 0x009AEF60 (RN571-1), 0x0041735A (two header opt-ins, then
  DIFFER 189v190), 0x00412D20 (identity stand-in; the shared GFSerialiseVectorBinaryIn body DIFFERs 144v140), 0x00AC1160 (header
  CCountedPointer DIFFER 325v263).

## Gates run on every N571 row (HEAD v new, same tree)
runpair (vland --recheck-landed) RELOCATION_MATCH both sides; objcmp leaf raw-equal + relocation offsets equal; .drectve equal
(0x00405350 gains the NF531-1 /alternatename, see P1); pk_all --leaf (gained pick-any copies EQ or leafref n reach n; no
leaf-referenced NEQ); strict r449d not worse (P1 / P3 same, P4 HEADER_POLICY -> RELOCATION_MATCH, P5 RELOCATION_MATCH both);
name_gate HEAD (full self) v new: never worse (P3 00408900 6 -> 1, both HEAD lines; P4 4 -> PASS; P5 4 -> PASS); laymove
SAME_OFFSET for every moved class (P1 23/23, P3 14/14); P4 / P5 layout lines read DIFF only because HEAD's stand-ins were
method-only stubs (CPlayerManager vptr-only sizeof 4; empty CAllocator sizeof 1 for the 8-byte counted-pointer datum): neither body
touches a field; definer links with planted controls, 0 duplicates (P4 linked once per Option S unit: RN571-3); s_unit_check
--objdir OK for the P4 unit; rederive of every witnessed table line; old-spelling census (source grep) for every replaced spelling;
T3 scan of every unit row and relocation target (T3_PULL.tsv, 17 lines, line numbers re-read at bf1dcff62c).

## Things the coordinator should know
- The landing marker appeared twice; every compile / copy / lock after a HEAD move was re-checked (orig/ cmp at bf1dcff62c).
- 0x0044C71F's landed caller 0x004175E5 is a HOLD: it is read-only here (census compile + definer link); its existing table line
  ?Set@CGameDefinitionManager@@SIXPAV1@@Z -> 0x0044C71F now agrees with the self.
- 0x00409090 is outside the pool: the old-spelling census showed it emitting ?GetSupportedAntialiasingLevels@.. at 0x009C05C0
  untabled, so it joined 0x00409140's unit (locked).
- 0x0044C030's test and the P3 rows' tests are HEAD's self-contained tests (unchanged, PASS; RHP11-3 debt by class).
- FOLLOWUPS F571-1: 0x004364C0 is a plain row port (recipe from 0x00434A00, not probed) that would close 0x004348D0.
- CMainGameComponent.h's INIT_PASS30 / CGameDefinitionManager.h's SET_OWNER_PASS30 branches had no includer; 0x0044C71F is now
  SET_OWNER_PASS30's first includer.
