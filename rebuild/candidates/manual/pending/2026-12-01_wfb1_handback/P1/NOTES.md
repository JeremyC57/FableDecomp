# WFB1P1 — wfb1 POOL_1 (14 baked_address rows, all 0x01230BA0 = ??_7CDefPointeeBase@@6B@) — 2026-12-01

Verdicts (VERDICTS.tsv; every row probed): ported 8 / header_lane 5 / held 1.

- ported (batches/B1, 8 units, each its own unit, kind `-`): 0x00453B15, 0x00453BC4, 0x004563C9, 0x004E0545, 0x004E0DEB, 0x004E0FCE,
  0x004E30C8, 0x004E3E89
- header_lane: 0x004E13DF (F-B1-1, opt-in on engine/CKrakenDef.h, overlay proven), 0x004DFE94 / 0x004E0B7D / 0x004E2B2C / 0x004E3E0B
  (F-B1-2, four new headers, overlay proven)
- held: 0x004E108C (F-B1-3: R499-2 stand-in callee 0x004DF9CC + co-binder 0x004E2D89 needed)

## What the rows are
Every pool row is the (non-deleting) destructor of a def class: RTTI of the vftable whose slot 0 is the row's only caller gives
C<X>Def : CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource (tools/rtti.py; the catalog names already say ~C<X>Def, the
landed sources were shared free stand-ins `OnDie(CTCInventoryItem*)`). Retail frees the class's STLport vector member(s), then the base
chain is inline: ~CSubDefClassBase and ~CDefClassBase are empty, the user-declared inline ~CDefPointeeBase stores its vftable (the baked
0x01230BA0), and ~CResource 0x009FC550 is the tail jump. No derived vftable store: the derived destructor is the implicit one.
The fix: include the class's engine header and let VC7.1 emit the implicit `??1C<X>Def@@UAE@XZ` COMDAT through a qualified call in a small
harness function (the landed CBrainDef 0x00459ABE form). The `mov [esi], imm32` now carries a DIR32 to `??_7CDefPointeeBase@@6B@`.

## Run dir batches/B1 (land_scripted; RESULTS.tsv verdict ACCEPT x 8)
No header change, no includers (evidence/includers.txt: 0 each; orig/ cmp-equal to the repo files at hand-back). Tests unchanged (the HEAD
tests are standalone and PASS on both sides; no tests/ dir). HEAD moved once during the work (the wfm2 landing, marker 15:22-15:27); orig/,
head/payload.json, the sandbox and both tracker runs were all taken after it.

Gates (evidence under batches/B1/evidence/):
- vland --recheck-landed HEAD v new (vland/vland_B1{h,n}.txt): RELOCATION_MATCH PASS both sides, all 8; the new graded symbol is each
  row's `??1C<X>Def@@UAE@XZ`.
- strict r449d (vland/strict_B1{h,n}.txt): HEADER_POLICY x 8 at HEAD -> RELOCATION_MATCH PASS x 8 new. Better, never worse.
- leaf compare, relocation-masked as the wfb1 brief asks (maskcmp/, tools/maskcmp.py): MASKED_EQUAL on all 8 (0 differing bytes outside
  the new object's relocation fields, every HEAD relocation kept at its offset and type), and exactly ONE new relocation per row: DIR32
  `??_7CDefPointeeBase@@6B@` at leaf offset 0x13 (0x27 for 0x00453B15) where HEAD's bytes hold the immediate 0x01230BA0. objcmp's plain
  line reads RAW_DIFF / RELOC_OFFSETS_DIFF for exactly that reason (SUMMARY.txt). `.drectve` equal on all 8.
- the new relocation's target is the baked address: callee pairs differential (callee/*_diff.txt: one gained line `01230ba0
  ??_7CDefPointeeBase@@6B@ x1` per row) and absolute (callee_abs.txt: ??1CResource SELF of 0x009FC550, _free SELF of 0x00BFEA14,
  ??_7CDefPointeeBase TABLE at 0x01230BA0).
- purity (purity.tsv, tools/purity1.py over crawl/purity.py): before = baked_address (0x01230BA0) x 8, after = genuine x 8.
- pk_all --leaf on every new object (pk/, pk_SUMMARY.txt): 0 NEQ, `# leaf` names each self. Gained copies: 105 pick-any NOADDR + 8 strong
  NOADDR (the harness functions), all leafref n / reach n; ??1vector<long> EQ at its table address 0x00CD2D0B (5 rows). With
  `--addrs ??_GCDefPointeeBase@@UAEPAXI@Z=0042d9a0` (pk_addrs/): EQ 36 / 36 on all 8.
  - This needed F519-3: with `#pragma optimize("s",on)` BEFORE the includes that copy was the size-optimised 34-byte form and read NEQ at
    0x0042D9A0 (evidence/pragma_before_run/pk_addrs/ at the top of the folder). With the pragma after the includes it is EQ and the leaf
    still matches; all rows and held drafts carry the pragma after the includes.
- vftable (witness501s slots_obj + derive on the new objects; slot_summary.txt, slot_PAIRS.tsv): each object emits one vftable,
  `??_7CDefPointeeBase@@6B@` (resolved single_line to 0x01230BA0), 10 slots: slots 1-9 slot_match_exact (the symbol is the target's self),
  slot 0 `??_ECDefPointeeBase@@UAEPAXI@Z` -> 0x0042D9A0 is a pair the table lacks (target self is a stand-in). Not added (R527-1); the
  copy reads EQ. RN-B1-1 / D-B1-1 / F-B1-5. No ??_7 of a derived class is defined (definer sets: HEAD 0, new 2 = ??_7CDefPointeeBase,
  ??_GCDefPointeeBase; syms/*_diff.txt).
- name_gate like for like (name_gate/): HEAD FAIL (4) [stand-in self, 2 x SHARED_HEADER_AVAILABLE, BAKED_ADDRESS] -> new PASS, all 8.
- laymove r3 (layout/laymove.tsv, 17 lines, all numeric): 9 member lines SAME_OFFSET (the freed pointer of the HEAD stub = the vector
  member of the header class). 8 `sizeof` lines DIFF, each a HEAD stub truncated right after the freed member against the full header
  class (NF531-2 / RN571-4 form): no sizeof use in any row, no other member read; retail sizes in layout/SIZES.tsv (header size assert on
  7 of 8, CTextureReplacementDef has none; each = struct_layouts_egor size less 4 per STLport container).
- definer link with planted control (link_B1.txt, link_B1plant.txt; expected counts written first in link_B1_expected.txt): HEAD 5
  duplicates (the shared stand-in selves), new 0; with the plant HEAD 6, new exactly 1 (the planted harness symbol). 0 new duplicates.
  No landed row outside the run has a self equal to any of the 63 names the new objects define.
- table: no reloc_bindings line is witnessed by any of the 8 rows at HEAD; the three new-object pairs are tabled under other witnesses
  (rederive.txt: NF517). TABLE_CHANGES.tsv / HAND_TABLE_CHANGES.tsv: header only (apply_table --dry: {} misses 0, multi-target 21 -> 21).
  No table add: `??_7CDefPointeeBase@@6B@` (Ego_d carved set only: one PDB) -> 01230ba0 is already a line (witness 0x0042D910).
- old-spelling census: nothing is deleted from the table, so there is no table spelling to census. The old selves are the shared
  stand-ins of the T3 flatten2 clusters; other landed rows keep defining them (HEAD link duplicates show it).
- tracker dry run (tracker/: trk_sandbox25 base and B1 run on the same tree, REPO_STABLE stamp equal; expected moves written before the
  run in expected_written_before_run.txt): exactly the 8 expected moves, split_unknown -> split_fixable (2 spellings before and after:
  the row's ??_G binder keeps its stand-in callee spelling; a narrowing, R513-2); 0 new splits, 0 other changes. Totals: split_unknown
  6,193 -> 6,185, split_fixable 3,662 -> 3,670, agree_pdb 32,802 unchanged. None of the 8 closes to agree_pdb in this batch: that takes
  the rebind of the 8 scalar-deleting-destructor binders (F-B1-4), which are outside this pool.
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt): close flatten2 0x00453BC4 (line 1568) and 0x004563C9 (line 1571): the rows leave the
  shared-name cluster with their own PDB identity; pull_and_restore nf303 0x009FC550 (line 730, a relocation target, unchanged). The
  lander needs `--release-t3 flatten2` for the two rows (or they hold on T3_PORT_QUEUE).
- PDB attribution (pdb_sets.tsv, exact-line greps of the three sets): ??1CVillagePeopleDef / CFishingDef / CTurncoatDef / CExplosionDef in
  Ego_r + FableWin; ??1CHitLocationsDef / CTextureReplacementDef / CCreatureGeneratorDef / CReplaceableMeshDef in FableWin only (one PDB).
  No descriptive names; relabel.tsv is empty (catalog module and name are already C<X>Def / C<X>Def::~C<X>Def).

## Things the coordinator should know
- The harness functions `Destroy<Class>(C<X>Def*)` are strong, non-retail symbols (one per row, unique names), as in 0x00459ABE.
- 0x004E13DF, the four headerless classes and 0x004E108C all have ready, graded drafts in drafts_held/ (see FOLLOWUPS.tsv).
- One slip: my first probe (q.py on 0x00453BC4, 15:23) ran while LANDING_IN_PROGRESS was up (created 15:22; I had checked it earlier and
  not again right before the compile). It was a read-only compile into the lane's $S/wine/q/00453bc4 (q.py's own work dir, outside my
  folder: left in place); nothing of it is used. Every later compile, base, orig copy and lock was taken after the marker cleared, and the
  scripts check it. I waited for the marker with tools/wait_marker.py (a blocking inotify read: no sleep, no polling).
- A second slip: one shell line of mine ran `cp tracker/spec_B1.json /dev/null` (a leftover no-op; the brief forbids /dev/null as a cp
  file argument). Nothing was changed by it.
- Hash-keyed lists (evidence/hash_lists.txt): naming_status.row_sha1 of the 8 HEAD sources has no line in any rebuild/oracles/*.tsv or
  naming/*.tsv (54 files): no replacement line is needed.
- Claims: rebuild/candidates/manual/COORDINATION_CLAIMS.tsv has the coordinator's own open line `wfb1 pool 1: baked_address fixes`
  naming all 14 pool addresses (status claimed); no other claim line names a B1 row. The lander / land_check `--claim` closes it.
- RN-B1-1's remark that landed rows already emit the ??_7CDefPointeeBase slot-0 pair at HEAD is an expectation (0x0042D910 witnesses
  the ??_7 line); I did not compile a HEAD census object for it.
- tools/: WN2A's toolkit (wfn2 P1) with the folder path changed, plus mine: rtti.py, maskcmp.py, purity1.py, mkspec.py, gates2.sh,
  wait_marker.py. tools/PATCHES is empty (no lane tool was patched).
- work/ keeps only logs and the two tracker record dumps (base_rec.json, b1_rec.json); nothing of work/ is part of the hand-back.
- Locks: WFB1P1 on the 14 pool rows, all released (LOCKS.txt).
