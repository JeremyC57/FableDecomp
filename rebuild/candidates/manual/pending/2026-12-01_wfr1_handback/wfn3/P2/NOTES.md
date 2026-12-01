# WN3B — wfn3 POOL_2 (8 items, 13 landed rows: respell follow-ups of wfb1 / wfn2) — 2026-12-01

**Read first (lander):**
- Unit 0x00880200 (rows 00880200, 008e5480, 007243c0) needs the header change `batches/N2/ov/engine/CTCPhysicsBase.h` (diff beside it) and
  `batches/N2/tests/007243c0_test.cpp`. Header and rows land together: on the header alone HEAD 0x007243C0 does not compile (it calls
  GetGroundHeight), and on the rows alone 0x00880200 / 0x007243C0 do not compile. The overlay was re-diffed against the repo header at
  hand-back (8 changed lines, same line count 682); no repo file under rebuild/ is newer than my LOCKS.txt.
- One NEW_SPLIT line is expected and stated: 0x012B5A80 standin -> split_unknown (RN-N2-1). If refused, drop three lines: the
  `add ??_7CCodaListener@@6B@` line of TABLE_CHANGES.tsv, the 012b5a80 line of DESCRIPTIVE.tsv and the 012b5a80 line of EXPECTED_MOVES.tsv.
- Reservations to release: T3 column 2 names 005db470 (line 2273), 005e0010 (1717), 00a19b50 (2408), 00a19b60 (2409); T3 text names
  00880200 (line 1041, column 2 is 0x006AF630) and 0087b910 (line 1377, column 2 is 0x0084D080); HOLDS.tsv lines 314 (0087b910),
  320 (00880200), 334 (00c3d7b0); claim line 932 (wfn3 pool 2). T3_PULL.tsv has all 17 T3 lines (6 close, 11 pull_and_restore).

Verdicts (VERDICTS.tsv; every address probed with a compile): **ported 13 / 13** (items F-B3-5, F-B4-3, F-B3-7, F-B1P2-8, F-B1P2-5,
RN-W2C-1, wfn2-pull, PRIORITY). One run dir, `batches/N2` (RESULTS.tsv verdict ACCEPT x 13).

## What each item became
| item | rows | HEAD | new |
|---|---|---|---|
| F-B3-5 | 00a19b50, 00a19b60 | one shared free stand-in `?CANavQuadTreeNode_GetNeighbours@@YIHXZ` | the two FableWin overloads on engine/CANavQuadTreeNode.h; slot pairs 2 / 1 of `??_7CANavQuadTreeNode@@6B@` in HAND |
| F-B4-3 | 00a63240, 00a63140 | `?DoLock@CVertexBufferWin32@@QAEPAXKKK@Z` on row-local models; `?M@C00a63140@@QAEJXZ` | Ego_r + FableWin `...@@EAEPAEKKK@Z` / `?DoSizeof@..@@EBEKXZ` on engine headers; slot pairs 1 / 4 of `??_7CVertexBufferWin32@@6B@` in HAND |
| F-B3-7 | 00b48e10 | `...Release...@@UAEXXZ` (row-local model, public) | Ego_r + FableWin `...@@EAEXXZ` on engine/CDynamicObjectHeap.h |
| F-B1P2-8 | 005db470, 005e0010 | free stand-in Clone; `??_GCIVCountedPointeeBase` (another class's name) | PDB Clone and FableWin `??_GCAnimComponentStrikeSpeedMultiplier` on the engine header; slot-5 pair in TABLE_CHANGES |
| F-B1P2-5 | 00c3d7b0 | `?fn_00c3d7b0@@YIXPAURM@@@Z`, typed-in vftable address | `??1CCodaListener@@UAE@XZ` on engine/CCodaListener.h; `??_7CCodaListener@@6B@` tabled (RN-B1P2-1), descriptive x 2 |
| RN-W2C-1 | 0087b910 | own-vptr row-local CTrack, `Refresh_0084d080` | CTrack : CCameraPointModeBase : CBase (engine/NCameraModes_CBase.h), binds PDB GetCamTools; self the PDB virtual spelling |
| wfn2-pull | 00880200, 008e5480, 007243c0 | `CSpellContainerList::AddChild` over two extern "C" stubs; callers bind `GetGroundHeight` (no PDB set) | Ego_r + FableWin `?GetGroundSizeZAt@CTCPhysicsBase@@IBEMABVC3DVector@@@Z`, both callers and the header opt-in respelled |
| PRIORITY | 0096aad0 | 10 row-local classes + a forced-inline helper, binds `FindValidCombatPositions` | full port onto the engine headers; binds PDB GetValidJumpPosition and CThingCreatureBase::GetCombatTypeDef |

## Gates (evidence under batches/N2/evidence/; all from the final run over the final 13 rows)
- vland --recheck-landed HEAD v new (vland/vland_N2{h,n}.txt): HEAD 9 RELOCATION_MATCH + 4 MATCH, new the same, test PASS x 13 both sides
  (new 0x007243C0 with tests/007243c0_test.cpp; the other 12 HEAD tests are standalone and unchanged). Overlay on the new side only.
- strict r449d (vland/strict_N2{h,n}.txt): HEAD HEADER_POLICY x 7 -> new x 2 (0x0087B910, 0x008E5480: both HEADER_POLICY at HEAD too; not
  worse anywhere, better on 5). Why the two cannot leave it: hdr_cannot_serve.txt.
- leaf compare (objcmp/, SUMMARY.txt): RAW_EQUAL with RELOC_OFFSETS_EQUAL on 12 rows; 0x00C3D7B0 is MASKED_EQUAL (maskcmp/: 0 differing
  bytes outside relocation fields, every HEAD relocation kept, one new DIR32 at offset 2 whose HEAD immediate is 0x012B5A80, the typed-in
  vftable address). `.drectve` equal on all 13. Every `// Leaf:` line names a symbol its new object defines (SUMMARY.txt `defined=`).
- purity (purity.tsv): 0x00C3D7B0 baked_address -> genuine; the other 12 genuine -> genuine.
- callee pairs differential (callee/*_diff.txt) and absolute (callee_abs.txt, against the dry run's records): every new pair SELF or
  TABLE except ??_7CCodaListener (NOT_BOUND until TABLE_CHANGES applies), ??1CCodaObject -> 0x00C4CF40 (not tabled: D-N2-3) and
  ?g_BlockNeighbourOffsets@@3QBVC2DCoordI@@B x 2 of 0x007243C0 (untabled at HEAD too; not touched).
- pk_all --leaf on every new object (pk/, and with retail addresses pk_addrs/): 0 NEQ on all 13 new and all 13 HEAD objects; `# leaf` names
  each self. Gained copies with a table address read EQ there: ?GFRandom@@YIKKPAK@Z at 0x004CDAE0, ?HasTC@CThing@@.. at 0x004118C0,
  ?test@?$bitset@$0BBC@@std@@.. at 0x00410DE0 (all 0x0096AAD0); kept: ??_GCIVCountedPointeeBase EQ at 0x004664E0 (0x005E0010), the two
  LowerBound copies EQ at 0x0040F020 / 0x004365B0. Every other gained copy is NOADDR, leafref n, reach n (inline header members, ??0 / ??1 /
  ??_G of CAnimComponentBase, ??_GCCodaListener: no table line names it, and the retail slot is the ??_E at 0x00C3D9A0).
- names made selves (pk_selfcensus/): the two landed objects that define a pick-any ??_GCAnimComponentStrikeSpeedMultiplier@@UAEPAXI@Z
  (0x005DD670, 0x005DF8E0) read it EQ at 0x005E0010. No other landed object of the census defines any of the 11 new selves
  (census SYMS; new-spelling source census: census_new.txt).
- name_gate like for like (name_gate/SUMMARY.txt): PASS on 7 (all FAIL at HEAD), fewer lines on 4 (0x0096AAD0 14 -> 1, 0x00A63240 7 -> 2,
  0x0087B910 7 -> 5, 0x008E5480 7 -> 6), equal counts on 2. Never more lines. Line-kind changes, stated: 0x0087B910 gains LOCAL_CLASS CCameraPointModeBase
  (RN-W2C-1) while losing the split, RELOC_NAME and self lines; 0x00C3D7B0 is 4 -> 4 by count only: LOCAL_CLASS RM and BAKED_ADDRESS go,
  two split_unknown lines come (the 0x00C4CF40 callee, now spelled ??1CCodaObject, and the 0x012B5A80 vftable, now a relocation) and the
  self line stays split_unknown; 0x007243C0 2 -> 2 and 0x008E5480 keep a RELOC_NAME line that the catalog relabel of 0x00880200 answers.
- laymove r3 (layout/laymove.tsv, 35 lines, all numeric; --new-inc ov): 31 SAME_OFFSET; 4 sizeof lines DIFF on HEAD stubs / truncated
  views (D-N2-8; retail sizes layout/SIZES.tsv). 0x00A19B50 / 0x00A19B60 have no line: HEAD is a free function with no class, and the new
  bodies touch no member (`return 0`).
- vftables (slots/: witness501s slots_obj + derive on the 13 new objects): two objects emit a watched vftable. 0x005E0010:
  ??_7CAnimComponentStrikeSpeedMultiplier@@6B@ 9 slots = retail's 9 (8 other-witness self pairs, slot 0 self_target, slot 5 the Clone add).
  0x00C3D7B0: ??_7CCodaListener@@6B@ 1 slot = retail's 1 (nf520_slots.txt: the dword after 0x012B5A80 starts the next vftable).
- NF520 (nf520_slots.txt): no run address is named from two unrelated classes.
- definer link with planted control (link_N2_expected.txt written first; link_N2.txt, link_N2plant.txt, link_N2gfr.txt): see the result
  paragraph in link_N2_expected.txt. HEAD 2 duplicates, new 1; the plant adds exactly 1 on each side (not vacuous). The new side's one line,
  ?GFRandom@@YIKKPAK@Z of 0x0096AAD0 against the NoDuplicates owner 0x004CDAE0, was NOT in my prediction: it is the pair 113 landed rows
  carry (R-WFM2-DUP; shown for the sibling 0x0096A3C0 in link_N2gfr.txt), DEBT D-N2-2. HEAD's second line (?MakeOne@@YAPAXXZ shared with
  0x004664E0) was not predicted either; the new row renames its harness, so it is gone.
- table (rederive.txt, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, apply_table_dry.txt): 7 lines the rows witness no longer reproduce ->
  6 deletes + 1 replace; 2 adds (??_7CCodaListener, the Clone slot pair); HAND 4 slot adds (R527-1). apply_table --dry: TABLE add 2 /
  delete 6 / replace 1, HAND add 4, misses 0, multi-target 21 -> 21.
- old-spelling census (census.txt): each dropped spelling is spelled by run rows only (plus the header block the unit respells).
- tracker dry run (tracker/: trk_sandbox25 base and N2 on one tree, REPO_STABLE stamps equal; expected_written_before_run.txt): moves =
  EXPECTED_MOVES.tsv exactly, as predicted: 12 addresses -> agree_pdb (agree_pdb 32,809 -> 32,821) and 0x012B5A80 standin -> split_unknown.
  Narrowings: 0063a300 3 -> 2, 00666d10 6 -> 5, 00c3d7b0 3 -> 2, 00c4cf40 3 -> 2. One NEW_SPLIT (0x012B5A80, predicted; RN-N2-1).
  The dry run applied relabel.tsv, DESCRIPTIVE.tsv and both table files (spec_N2.json); its sandbox table equals HEAD + apply_table of
  both files but for the witness of one pair (GetGroundSizeZAt -> 0x00880200 recorded under 007243c0, mine names 008e5480).
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt): tools/t3wide.py, every column, with and without 0x, rows + relocation targets + slot targets +
  vftables + gained-copy addresses: 23 hits on 17 lines.
- hash-keyed lists (hash_lists.txt): no line for any of the 13 HEAD sources.
- PDB attribution (pdb_sets.tsv, exact-line counts): see the table; ??1CCodaListener, ??_7CCodaListener, ??1CCodaObject are in no set.
  The GameCODA SDK library is not on this lane ($FABLE_THIRDPARTY holds LZO only): the basis is NF's record, not re-read by me.

## Vftable census (R527-1; evidence/slots/, README.txt there)
531 landed rows compiled at HEAD (every one MATCH / RELOCATION_MATCH PASS; the selection rule is in slots/README.txt, it is not a full-tree
compile). Emitters of each vftable whose slot pair the unit tables:
- `??_7CANavQuadTreeNode@@6B@` (0x0129CBBC, retail 23 slots): 15 landed objects. 0x0122AAD0 emits 23 slots, 0x00A79930 16, 0x00A76A80 and
  0x00A76370 2, eleven emit 1 (00a19c00 00a1cb40 00a75c20 00a76580 00a768c0 00a76900 00a76a30 00a772d0 00a7a570 00a7d990 012243d0).
  Slot 1 carries the FableWin spelling in 0122aad0 / 00a79930 / 00a76a80, slot 2 in 0122aad0 / 00a79930. HAND witness: 0x0122AAD0.
- `??_7CVertexBufferWin32@@6B@` (0x0129BA20, retail 5 slots): 29 landed objects. Eleven emit the 5-slot header table with DoLock / DoSizeof in
  slots 1 / 4 (009e2830 009e2890 00a8e160 00a8eda0 00b564c0 00b625e0 00b71880 00b73760 00b8dcd0 00bc14e0 00bda3d0), seven a row-local 2-slot
  table, eleven a 1-slot table. HAND witness: 0x009E2830.
- `??_7CAnimComponentStrikeSpeedMultiplier@@6B@` (0x01255800, 9 slots): 0x005DD670, 0x005DF8E0 and the new 0x005E0010, identical slots.
  TABLE witness: 0x005E0010 (a row of the run).
- `??_7CMorphAction_00c3dcd0@@6B@` (the stand-in at 0x012B5A80): still emitted by 0x00C3DCD0 and 0x00C3CE50, so its line stays.
Made-up slot spellings in landed row-local models (D-N2-7) and the base spelling in two leaf vftable copies of 0x00A79930 (D-N2-9) are
HEAD debt of rows outside the unit; D-N2-9 says which two pairs must never be added.

## Things the coordinator should know
- Every gate above is from the last run (chain3) over the final rows. Order of work: first full run on 13 rows; then three rows changed
  (0x00A63240: forward-declared _D3DVERTEXBUFFER_DESC instead of a local struct; 0x0087B910: `virtual`; 0x008E5480: engine/C3DVector.h after
  the advisor's review asked for the probe) and the whole chain and both tracker runs were repeated. The tracker results were identical.
- 0x0096AAD0 is a full header port, not the binder respell alone: the header can serve, so a respell inside the row-local model would have
  been the 0x0088E340 block. The forced-inline helper of HEAD is not needed: plain statements with the header's inline GFRandom match once
  the creature reference is taken before the target position (first probe DIFFER 328 v 330, second RELOCATION_MATCH).
- 0x005E0010's HEAD self ??_GCIVCountedPointeeBase stays the self of 0x004664E0 and 34 other landed ??_G rows (the same rtti_conflict
  family; the tracker count goes 95 -> 94). Its harness is renamed MakeOne_005e0010 (as the landed sibling 0x005E0030), which also removes
  a HEAD LNK2005 against 0x004664E0's ?MakeOne@@YAPAXXZ.
- HEAD tests: 12 are standalone models (R-WFB1-TEST, D-N2-6). 0x007243C0's HEAD test links the row and stubs the old callee spelling, so the
  new row needs tests/007243c0_test.cpp (the stub respelled, protected const); with the HEAD test the new row is LINK_FAIL (probe p2).
- The dry run's table differs from HEAD + apply_table(TABLE + HAND) in one witness only (tracker/sandbox_table_vs_head_plus_changes.diff);
  the second tracker run used the final HAND witnesses.
- HEADER_QUEUE line 26 still lists GetNeighbours for 0x00A19B50 / 0x00A19B60: the header already declared both; F-N2-5.
- tools/: WFB1P3's toolkit with my folder path, plus probes.sh, census_wn3.sh, chain2.sh / chain3.sh, slotagg.py, t3wide.py, wait_file.py;
  runpair481 / strictpair485 / ng569 set FABLE_HDR_OVERLAY on the new side only; gates2.sh reads the batch's own addrs.tsv and passes
  --new-inc to laymove (tools/PATCHES/README.txt). No lane tool was patched. `rows` at the folder top is the toolkit's symlink to
  batches/N2/rows.
- work/ (not part of the hand-back) keeps logs, objects and ONE tracker record dump (work/trk/n2/status/rec.json); the base dump was
  removed after each compare. Free space stayed at 1.6 - 2.0 GB. drafts/ holds the row drafts, 0096aad0_hdr.cpp (the first, DIFFER body),
  0087b910_w3_asruled.cpp (RN-N2-3's fallback) and 008e5480_localc3d_probe.cpp.
- The landing marker was checked before every base, orig copy, lock and compile and was absent each time. No repo file changed during the
  work (find -newer LOCKS.txt: 0 files). orig/ sources and tests are cmp-equal to the repo at hand-back.
- I used one bounded `read -t` wait loop on a census marker file early on (my mistake against the no-busy-wait rule); later waits use
  tools/wait_file.py (inotify, no polling).
- Locks: WN3B on the 13 pool rows, released at hand-back (LOCKS.txt).
