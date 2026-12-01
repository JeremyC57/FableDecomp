# V1 — adversarial verification of wfb1 pool 1, batch B1 (porter WFB1P1) — 2026-12-01

Verdict: no block found on any of the 8 rows the porter calls ready. All 8 may land. One `fix` on the hand-back (T3_PULL misses a line),
the rest are notes. Everything below is from my own compiles and reads under V1/ (sandbox V1/work/rsroot, tools copied to V1/tools with
the folder path changed); the porter's folder was only read. Landing marker checked before every compile (absent each time). The repo
sources of the 8 rows were cmp-equal to the porter's orig/ at the start and again at the end of my run.

Rows: 00453b15 CVillagePeopleDef, 00453bc4 CHitLocationsDef, 004563c9 CTextureReplacementDef, 004e0545 CCreatureGeneratorDef,
004e0deb CFishingDef, 004e0fce CTurncoatDef, 004e30c8 CExplosionDef, 004e3e89 CReplaceableMeshDef.

## The seven checks
1. Purity (crawl/purity.py classify + baked_data_addresses + baked_string_addresses + crawl/baked_symbols, the landed_metrics.py rule,
   not the porter's wrapper): HEAD sources `baked_address` (0x01230BA0) x 8; new sources `genuine` x 8, empty baked list. Comments are
   stripped by the grader (the new sources name addresses only in comments).
2. vland --recheck-landed, stock, my own HEAD payload (recheck.py; JSON-equal to the porter's head/payload.json):
   non-strict HEAD RELOCATION_MATCH PASS x 8, new RELOCATION_MATCH PASS x 8 (graded symbol = each row's ??1C<X>Def@@UAE@XZ);
   strict (LANDVERIFY_STRICT_HEADERS=1) HEAD HEADER_POLICY x 8, new RELOCATION_MATCH PASS x 8. Logs: evidence/vland_B1{h,n}.txt,
   evidence/strict_B1{h,n}.txt.
3. The new relocation: in every new object the leaf COMDAT ??1C<X>Def@@UAE@XZ (not only the harness) carries one new relocation,
   IMAGE_REL_I386_DIR32 against the symbol ??_7CDefPointeeBase@@6B@ itself (not section+offset), in-place addend 0, at leaf offset 0x13
   (0x27 for 00453b15), exactly where HEAD's bytes hold the immediate 0x01230BA0. Masked leaf compare: 0 differing bytes outside
   relocation fields, every HEAD relocation kept (batches/B1/evidence/maskcmp/SUMMARY.txt; llvm-objdump -dr read by eye on 00453bc4).
   Symbol identity: data_vas.tsv line 74 `0x01230BA0 .rdata vftable RTTI .?AVCDefPointeeBase@@`; reloc_bindings.tsv line 124
   `??_7CDefPointeeBase@@6B@ 01230ba0` (witness 0042d910), single target; PDB sets: egod_carved_names.tsv only (one PDB, used as proven
   per the 2026-11-30 owner rule); not a made-up or stand-in symbol. Selves: ??1CVillagePeopleDef / CFishingDef / CTurncoatDef /
   CExplosionDef in egor + fablewin; ??1CHitLocationsDef / CTextureReplacementDef / CCreatureGeneratorDef / CReplaceableMeshDef in
   fablewin only. The porter's pdb_sets.tsv agrees with my greps.
4. What the new objects define (llvm-nm, pk_all --leaf, witness501s slots_obj):
   - pk_all --leaf: 0 NEQ on all 8; `# leaf` = the self; 105 pick-any NOADDR + 8 strong NOADDR, all leafref n / reach n;
     ??1?$vector@JV?$allocator@J@std@@@std@@QAE@XZ EQ 14/14 at 00cd2d0b (5 objects). With --addrs ??_GCDefPointeeBase@@UAEPAXI@Z=0042d9a0:
     EQ 36/36 on all 8.
   - Of the 63 distinct names the 8 objects define, only two are reloc_bindings symbols: ??_7CDefPointeeBase@@6B@ (01230ba0) and the
     vector<long> destructor (00cd2d0b, EQ). None equals a `// Leaf:` line of any landed row (39,542 Leaf lines) or a self_symbols.tsv
     symbol.
   - Vftable: one per object, ??_7CDefPointeeBase@@6B@, 10 slots. Slots 1-9 are the symbols reloc_bindings binds to exactly the retail
     slot targets of rtti-vtables-full.tsv (0042d930, 0042d940, 009fbef0, 0042d950, 0042d960, 0042d970, 0042d980, 009fbf00, 009fbf10).
     Slot 0 is ??_ECDefPointeeBase@@UAEPAXI@Z, a weak external onto the object's ??_G copy, which reads EQ at retail slot 0 0x0042D9A0.
     No ??_7 of a derived class is defined. So no NEQ vftable.
   - Strong symbols: only the harness ?Destroy<Class>@@YAXPAV<Class>@@@Z, one per object; `Destroy<Class>` occurs nowhere in
     rebuild/src or rebuild/include. The landed precedent 0x00459ABE has this exact form (read; it regrades RELOCATION_MATCH PASS).
5. Row-local class standing in for a header class (R520-2): none. Each new row includes engine/<Class>.h and defines no class; name_gate
   HEAD FAIL (4) -> new PASS x 8 (own run).
6. `__asm` / `naked` / `_emit` / `volatile`: none in rows/ or the tests.
7. Hand-back shape: RESULTS.tsv one header + 8 lines, verdict ACCEPT, old != new selves; UNITS.tsv 8 own units kind `-`; TABLE_CHANGES /
   HAND_TABLE_CHANGES header only (the three pairs of each row are already table lines under other witnesses, no add, so no non-PDB add);
   EXPECTED_MOVES.tsv = the 8 CHANGED lines of tracker/trkdiff_B1.tsv (split_unknown -> split_fixable, 2 -> 2 spellings), REPO_STABLE
   stamps equal; no binaries, no oracle.tsv, no byte dumps, no file over 300 KB outside work/. Locks: owner files read `released`.
   I did not re-run the tracker dry run or the definer link; I read their evidence files, and replaced the link's outside-definer check
   by the Leaf / self_symbols / strong-symbol greps above.

Layout (laymove r3, own run): 9 member lines SAME_OFFSET, numeric; 8 sizeof lines DIFF (truncated HEAD stub v full header class).
No row uses sizeof. Seven headers assert the size; see note N3.

## Problems
- FIX F1 (all 8 rows, hand-back only): T3_PULL.tsv misses T3_PORT_QUEUE.tsv line 3163 (tag nf415, column 2 `vtable`, column 3 `port`).
  Its reason column names 0x01230BA0 (the new relocation target of every B1 row) and describes exactly these rows ("38 rows ... store a
  retail vftable VA as an integer"); pending/2026-11-25_nf415_handback/HOLD_ROWS.tsv lists all 8. The porter's scan reads columns 2 / 3
  only (tools/t3scan571.py); R499-8 is "any column". Action wanted: pull_and_restore with the row count lowered (B1 answers 8 of the
  line's rows; it cannot close). The lander's T3 hold keys on `0x<addr>` in columns 2 / 3, so this line does not hold the rows.
- NOTE N1 (RN-B1-1, all 8): the slot-0 pair (??_ECDefPointeeBase@@UAEPAXI@Z, 0042d9a0) is not tabled. This is not new with B1: my HEAD
  census compile of the landed 0x0042D910 (RELOCATION_MATCH PASS) defines ??_7CDefPointeeBase@@6B@ with the same weak ??_E / ??_G pair
  (evidence/census_0042d910_nm.txt). The porter's "expected, not compiled" statement is now a compiled fact. Not adding the pair is
  consistent with R527-1; the ruling is the coordinator's.
- NOTE N2 (all 8): the tests are the unchanged HEAD tests, standalone models of the old free function that still type 0x1230ba0 in test
  code. PASS says nothing about the new source (same as the landed 0x00459ABE test). Purity grades sources only. Porter's DEBT D-B1-2.
- NOTE N3 (004563c9): engine/CTextureReplacementDef.h has no size assert. Retail 52 is derived, not asserted: struct_layouts_egor size
  56 with Entries (CArray, 16 bytes in Ego_r) at offset 40, STLport container 12. The freed member's offset 40 is byte-proven by the leaf.
- NOTE N4 (lander): 00453bc4 and 004563c9 need `--release-t3 flatten2` (lines 1568 / 1571, column 2 verbatim); nf303 line 730
  (0x009FC550) pull_and_restore; COORDINATION_CLAIMS.tsv line 919 (coordinator's own wfb1 pool 1 claim) is open and names the rows.
- NOTE N5 (porter slips, own report): one compile under the landing marker into $S/wine/q/00453bc4 (outside the folder, left in place),
  and one `cp <file> /dev/null`. Neither result is used by any gate I reproduced.
- NOTE N6: the census of other emitters of ??1C<X>Def is by grep, not by compile: the spellings are in no reloc_bindings line, no Leaf
  line and no self_symbols line; 40 landed sources include one of the eight headers (directly or through CTCFishing.h, CTCDExplosion.h,
  NGraphicAppearance_CTCGraphicAppearanceReplaceableMesh.h) and none spells `delete` or `~C<X>Def`.
- NOTE N7: the repo file names of the rows keep the old stand-in stems (CTCInventoryItem_OnDie_<addr>.cpp, CCompressedMemoryDataInputStream_..);
  the catalog names are already ~C<X>Def.

## Not verified by me
The six rows outside B1 (header_lane 5, held 1) and their drafts / overlays: not regraded. The tracker dry run and definer link: read only.

## Added after review
- Class identity (five rows have byte-identical bodies freeing +0x28, so no byte gate tells them apart): for each row, the only
  reloc_bindings witness of the row's address is its binder (00453af9, 00453ba8, 004563ad, 004e0529, 004e0dcf, 004e0fb2, 004e30ac,
  004e3e6d), and rebuild/manifest/rtti-vtables-full.tsv has that binder as slot 0 of exactly one vtable (n_slots_of_func 1) whose RTTI
  class is the row's class: CVillagePeopleDef 01232c4c, CHitLocationsDef 01232cb4, CTextureReplacementDef 01233074,
  CCreatureGeneratorDef 01241384, CFishingDef 012418c4, CTurncoatDef 0124193c, CExplosionDef 012425f4, CReplaceableMeshDef 012430bc.
  All 8 match: the PDB self of each row is the right class's destructor (RTTI is the second source beside the PDB name).
- NOTE N8 (strict gate reading): strict HEAD is HEADER_POLICY, not a match, on all 8 (the row-local stand-in models the port removes);
  strict new is RELOCATION_MATCH PASS. The brief's strict rule is "not worse"; this is better. Not a skipped gate.
- F1's exact missing T3_PULL line: `B1 <tab> nf415 <tab> vtable <tab> 3163 <tab> pull_and_restore` (column 2 verbatim is `vtable`).
