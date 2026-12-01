# WFB1P4 — wfb1 POOL_4 (11 baked_address rows, mixed targets) — 2026-12-01

Verdicts (VERDICTS.tsv; every row probed with a compiled, graded draft): ported 6 / header_lane 4 / held 1.

- ported (batches/B4, 6 units, each its own unit, kind `-`): 0x0047756C, 0x00788198, 0x00AF89F0, 0x00B564C0, 0x00C0C950, 0x00C5E480
- header_lane: 0x004C7AC0 (F-B4-1: one declaration in engine/CThingManager.h + the 0x0051DF80 / 0x004C97B0 respell), 0x0099A410 (F-B4-2: it is
  HEADER_QUEUE.tsv line 40, `CBaseClass inline dtor`), 0x0122AC90 / 0x0122ACB0 (F-B4-6: an inline-destructor opt-in in engine/CDynamicObjectHeap.h)
- held: 0x00C22A00 (RN-B4-1: the vftable's class has no provable name)

## What the rows are, and the fix per kind
- vftable, real class whose engine header serves as it stands:
  - 0x00B564C0 = ~CVertexBufferWin32 and 0x00C5E480 = ~CSalThread: the header's inline destructor, emitted through P1's qualified-call harness.
  - 0x00AF89F0 = ~CDynamicObjectHeap<156,2100>: the header declares the destructor without a body; the row defines it (the body is the row's own
    self) and instantiates the destructor alone.
  - 0x0047756C = the implicit CEngineLocalDetailObjectDef copy constructor on the retail-model header (the HEAD row used the _quarantine donor
    headers under aliases plus a projection with a vptr data member).
- vftable, header lacks the inline body: 0x0122AC90 / 0x0122ACB0 are the atexit thunks of the static heaps LOCAL_HEAP_CParticle / LOCAL_HEAP_CDecal
  (PDB names); they expand ~CDynamicObjectHeap on the global. I first ported them with the destructor body defined in-row and ran the full
  gates on that form (all passed: evidence/thunks_rowlocal_form/, drafts_held/*_rowlocal_body.cpp), then moved them to header_lane: the body is
  not their self, the brief names "the inline body" as a header-lane case, and BRIEF_NF_BATCH.md has no ruling allowing an in-row body for a
  header-declared callee. The overlay form matches too (F-B4-6).
- .data global: 0x00788198 pushes the anonymous-namespace STrapCycle: only the address expression changes (model, self and callee stay stand-ins;
  the real port needs a header declaration: F-B4-4).
- .idata: 0x00C0C950 calls MSVCR71 _strrev (the pool file and data_vas agree; the row had called it `free`): a dllimport declaration; the rest of
  the mis-modelled row stays for T3 nf415 (F-B4-5).

## Run dir batches/B4 (land_scripted; RESULTS.tsv verdict ACCEPT x 6)
No header change, no overlay, no includers (evidence/includers.txt). Tests unchanged: all 6 HEAD tests are standalone and PASS on both sides (no
tests/ dir). orig/ is cmp-equal to the repo at hand-back (evidence/orig_fresh.txt); the repo's catalog and table mtimes (15:22 / 15:27) predate
my first sandbox copy (15:57), compile (15:59) and orig copy (16:02). head/payload.json, the link runs, the slot read and the tracker run were
redone for the 6-row batch after the two thunks left it; the vland / strict logs are of the 8-row run (they still list the two thunks).

Gates (evidence under batches/B4/evidence/):
- vland --recheck-landed HEAD v new (vland/vland_B4{h,n}.txt): RELOCATION_MATCH PASS both sides, all 6.
- strict r449d (vland/strict_B4{h,n}.txt): HEAD HEADER_POLICY x 4 (0047756c, 00af89f0, 00b564c0, 00c5e480) -> RELOCATION_MATCH PASS; 00788198 and
  00c0c950 PASS = PASS. Better, never worse.
- leaf compare, relocation-masked as the wfb1 brief asks (maskcmp/SUMMARY.txt): MASKED_EQUAL on all 6, 0 differing bytes outside the new object's
  relocation fields, every HEAD relocation kept at its offset and type, and exactly ONE new relocation per row, a DIR32 where HEAD's bytes hold
  the baked address: ??_7CEngineLocalDetailObjectDef@@6B@ 0x0123634C / ?STrapCycle@?A0x..@@3VCCharString@@A 0x013BAE00 /
  ??_7?$CDynamicObjectHeap@$0JM@$0IDE@@@6B@ 0x0129F644 / ??_7CVertexBufferWin32@@6B@ 0x0129BA20 / __imp___strrev 0x014401B8 / ??_7CSalThread@@6B@
  0x012B90EC. objcmp's plain line reads RAW_DIFF / RELOC_OFFSETS_DIFF for that reason (SUMMARY.txt). `.drectve` equal on all 6.
- callee pairs: differential (callee/*_diff.txt: the gained baked-target line per row, plus the stand-in -> real renames at unchanged targets on
  00af89f0 and 00b564c0) and absolute (callee_abs.txt: every new pair is the target's SELF or a TABLE pair, except the two TABLE_CHANGES adds).
- purity (purity.tsv, tools/purity1.py over crawl/purity.py): HEAD baked_address x 6 -> new genuine x 6.
- pk_all --leaf on every new object (pk/, pk_addrs/SUMMARY.txt with pk_addrs/addrs.tsv): 0 NEQ, `# leaf` names each self. Gained copies:
  ??_GCEngineLocalDetailObjectDef EQ at 0x00477943; ??_G<156,2100> EQ at 0x00AF8A70; ??_GCVertexBufferWin32 EQ at 0x009E2890; ??_GCSalThread EQ
  at 0x00C5E4A0. NOADDR, leafref n / reach n: the three harness functions (strong), the harness placement operator new of 0047756c (pick-any,
  5 B), ??1CVertexBufferBase@@UAE@XZ (pick-any, 5 B), ?Close@CSalThread@@QAEXXZ (pick-any, the header's inline); none of those names is in
  reloc_bindings.tsv, self_symbols.tsv or a tracker record (grep), so there is no table address to read them at.
- names made selves (selfcensus/SUMMARY.txt): 64 HEAD census objects compiled (every landed row defining FABLE_RETAIL_CVERTEXBUFFERWIN32, 49;
  every row defining FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS, 10; 0x01224540; the 4 outside ??_G rows). 4 define one of the three new selves
  (??1CSalThread in 00c5e4a0 / 00c5eca0 / 00c5ed90; ??1<156,2100> in 01224540), all EQ at the row's address; none defines ??1CVertexBufferWin32.
  New-spelling census (R508-2): no table line binds ??1CSalThread@@UAE@XZ or the <156,2100> destructor anywhere; ??1CVertexBufferWin32@@UAE@XZ is
  bound once, to 0x00B564C0 (witness 0x00BB6520).
- vftables (witness501s slots_obj + derive on the 4 objects that emit one; slot_summary.txt, slot_PAIRS.tsv): 33 slots read, 29 exact /
  other-witness self; ??_7CSalThread has no rtti-vtables line (its single slot is the ??_E whose ??_G reads EQ at 0x00C5E4A0, retail slot 0);
  3 pairs the table lacks, not applied (slot_derived_add_NOT_APPLIED.tsv, RN-B4-4, D-B4-1). Every emitted ??_7 is the spelling the table already
  binds at the baked address, from the same header the landed witnesses use.
- name_gate like for like (name_gate/SUMMARY.txt): 0047756c FAIL (3) -> PASS; 00b564c0 FAIL -> PASS; 00af89f0 5 -> 1; 00c5e480 3 -> 1;
  00788198 5 = 5 (BAKED_ADDRESS gone, the per-TU ?A0x spelling line in its place: name_gate does not merge hashes, the tracker does);
  00c0c950: the gate refuses the fastcall-C leaf `@DtorMsgEventList_C@4` on both sides. Never worse.
- laymove r3 (layout/laymove.tsv, numeric offsets, all SAME_OFFSET; layout/NOTE.txt for the rows that touch no data member).
- definer link with planted control (link_B4.txt, link_B4plant.txt; expected counts written first in link_B4_expected.txt; the 4 outside
  definers of gained names compiled at HEAD and added to both sets, link_B4_outside.txt): HEAD 0 / new 0, with the plant 1 / 1 (the planted
  strong symbol on each side). 0 new duplicates.
- table (rederive.txt, TABLE_CHANGES.tsv, apply_table_dry.txt): 2 lines GONE -> delete (the stand-in callees of 00af89f0 / 00b564c0; census: no
  other landed source emits either spelling), 2 REPRODUCE, 2 adds (STrapCycle's per-TU spelling -> 013bae00, RN-B4-5; __imp___strrev -> 014401b8;
  bases in RN-B4-6). apply_table --dry: {'delete': 2, 'add': 2} misses 0, multi-target 21 -> 21. Every other new pair is tabled under another
  witness (NF517). HAND_TABLE_CHANGES.tsv: header only.
- tracker dry run (tracker/: base and B4 on the same tree, REPO_STABLE stamps equal; expected moves written before the first run in
  expected_written_before_run.txt; the 6-row rerun gives the same 7 record changes): exactly the expected moves, NEW_SPLIT 0.
  00b564c0 split_fixable -> agree_pdb; 00af8860 split_unknown -> agree_unverified (a callee target closes); 00af89f0 and 00c5e480
  agree_unverified -> agree_descriptive; new record 014401b8 agree_std; same status: 0099a300 split_pdb_multi 31 -> 30 spellings, 013bae00
  agree_descriptive with the new binder merged. Totals: agree_pdb 32,802 -> 32,803, agree_descriptive 2,085 -> 2,087, agree_std 5,344 -> 5,345,
  agree_unverified 3,606 -> 3,605, split_fixable 3,662 -> 3,661, split_unknown 6,193 -> 6,192. (The brief's base, 32,798, predates a landing;
  my base is a fresh run at the tree I worked on.) EXPECTED_MOVES.tsv lists the 5 status moves (`-` = no record in the base).
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt: every T3_PORT_QUEUE line naming a row or a relocation target of a row, 6 lines): close flatten2
  0x00C5E480; pull_and_restore nf404 (0x00C5E420 stays), nf415 x 2 (rewrite notes in the file), nf302 0x0078809B, nf309 0x0046EE98. The lander
  holds 00788198, 00c0c950 and 00c5e480 on T3_PORT_QUEUE until those lines are pulled.
- hash-keyed lists (evidence/hash_lists.txt): no row_sha1 of the HEAD sources is in any of the 54 oracle / naming lists.
- PDB attribution (evidence/pdb_sets.tsv, exact greps of the three sets): ??1CVertexBufferWin32@@UAE@XZ FableWin only (one PDB);
  ??0CEngineLocalDetailObjectDef@@QAE@ABV0@@Z Ego_r + FableWin; ??1CSalThread and the <156,2100> destructor in none (DESCRIPTIVE.tsv:
  one-source:gamecoda-sdk, best-evidence:header-template-instance). relabel.tsv / CATALOG.tsv: three catalog relabels (00af89f0, 00b564c0,
  00c5e480), included in the tracker dry run.

## Things the coordinator should know
- Two slips of mine, both no-ops: (1) one shell line ran `cp /dev/null /dev/null` (an unset-variable leftover; the brief forbids /dev/null as a
  cp file argument; cp refused it as the same file). (2) I did not re-test the landing marker by hand before every compile; the tools' own
  marker checks (probe569 / runpair481 / strictpair485 / census569 / job_trk) ran before each compile and none refused.
- The harness functions (`DestroyCVertexBufferWin32`, `DestroyCSalThread`, `CopyCEngineLocalDetailObjectDef` and its placement operator new
  for that class) are non-retail symbols, as in P1's rows.
- 0x00AF89F0 keeps its own in-row destructor body (its self); if F-B4-6's opt-in lands it can move to the opt-in + harness form.
- The five non-ported rows have graded drafts in drafts_held/ with their overlays in ov/ (evidence/probes/, evidence/purity_held.tsv:
  every draft grades genuine).
- 0x004C7AC0: its HOLDS.tsv line (008e5fb0 004c7ac0) is closed (HP23 landed); the T3 nf415 line 3165 is the open item, answered by F-B4-1.
- 0x00C22A00: the GameCODA SDK libraries I searched are another session's read-only copy (scratchpad sdk/gamecoda); no `Fralloc` string in any.
- tools/: P1's toolkit with the folder path changed; gates2.sh takes its pk addresses from evidence/pk_addrs/addrs.tsv. tools/PATCHES is
  empty (no lane tool patched). work/ keeps logs and the two tracker record dumps only; nothing of it is hand-back.
- Claims: COORDINATION_CLAIMS.tsv has the coordinator's open line `wfb1 pool 4: baked_address fixes` naming the 11 rows.
- Locks: WFB1P4 on the 11 pool rows, all released (LOCKS.txt).
