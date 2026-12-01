# WN4A — wfn4 POOL_1 (F-WN3A-3, F-WN3A-4, F-WH4B-AF-2; 15 addresses) — 2026-12-01, working tree = HEAD b64c6d6203 + the wfr3_tm landing (22:00; lwr3)

Verdicts (VERDICTS.tsv, every address probed with a VC7.1 compile): **ported 8 / header_lane 3 / held 4**.

| item | ported (batch N1) | not ported |
|---|---|---|
| F-WN3A-3 | 0x0042DA10 0x0042DA50 0x0042DA60 0x0042DA70 0x0042DAA0 0x00454993 (+ the six withheld slot pairs, HAND) | - |
| F-WN3A-4 | 0x004EABC2 0x004EAF10 (both AutoTiny table lines deleted) | header_lane 0x004EDAB7 0x004EAAD0 0x004EAE1E (F-WN4A-1) |
| F-WH4B-AF-2 | - | held 0x0073FE70 0x0073FF40 0x00938180 0x00938250 (cast form DIFFERs; F-WN4A-3, RN-WN4A-1) |

Tracker dry run (sandbox of the working tree with N1 applied: TABLE + HAND through apply_table, catalog relabels). **Same-tree base:
`lwr3/post_trk/trk/after.json`** (the coordinator's post-run of the wfr3_tm landing, 22:00; reloc_bindings / self_symbols / 0x0051DF80
changed at 22:00, after the brief's base lwr2 at 21:26): tracker/trkdiff_N1_vs_lwr3.tsv holds exactly the 10 lines below and nothing else.
**agree_pdb 32,831 -> 32,837 (+6), rtti_identified 1,961 -> 1,955 (-6)**; exactly the moves written before the run
(tracker/expected_written_before_run.txt); 0 new splits, 2 narrowings (0x004DA5E2 4 -> 3, 0x004DA5FE 3 -> 2 spellings); 0x004EABC2 3 -> 3
and 0x004EAF10 2 -> 2 (self respelled, still split_unknown). The first diff against lwr2 (tracker/trkdiff_N1.tsv) has one more line,
0x0051DF80 split_unknown -> split_fixable (touched_by `-`): that is the wfr3_tm landing's one expected move (lwr3/post_trk.log), not N1.

## What I found, item by item
- **F-WN3A-3.** All six stand-ins port onto the existing headers with no header edit: engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE)
  declares the five base virtuals, engine/CHitLocationsDef.h declares Copy. Each body is the base default (GetInstantiationName returns
  engine/CDefString.h's inline default, TablePos -1; the others return 0 / false). Copy keeps HEAD's two-statement body with the PDB
  parameter `const CDefClassBase*` and a static_cast to the class. The two GetPSubDefInfo overloads are told apart by the slot (14 const,
  15 non-const) as the header's overload note, the CParentDefClassBase overrides (0x009AD4A0 UBE / 0x009AD510 UAE) and the slot derive say.
  With the six selves respelled, the six withheld slot pairs of ??_7CHitLocationsDef@@6B@ (D-WN3A-1) go in as HAND adds (witness
  0x0045264E, outside the run: RN-WN3A-4). Slot derive (witness501s) on the compiled ??_7CHitLocationsDef emitters (0x0045264E,
  0x00453BA8; the other three includers of the header emit no such vftable): HEAD base 12 slot_missing; dry run 0 missing, 79
  slot_match_exact + 1 self_target of 80.
- **F-WN3A-4.** 0x004EABC2 / 0x004EAF10 are vector<T>::_M_clear (same body as the landed ~vector rows 0x004DF9CC / 0x004DF9EF; the
  operator= grow paths call them). Explicit instantiation of the header's protected inline _M_clear in the 0x004DF9CC form matches
  (RELOCATION_MATCH, 35/35). Their only stand-in callee spellings, the ?AutoTinyFinishRead_ lines that wfn3 rewitnessed onto them, have
  no landed emitter left: TABLE_CHANGES deletes (full R522-6 census in evidence/oldspelling_census.tsv). The other three binders do not
  port onto the header as it stands (probes in evidence/probes/): erase DIFFERs 53 v 60 (twice), operator= 222 v 242, and the
  CShoveHaPennyRegionDef operator= does not compile (the class is abstract in its header). Exact opt-ins in VERDICTS / F-WN4A-1.
  0x004DA5E2 / 0x004DA5FE therefore stay split (3 / 2 spellings) until F-WN4A-1; 0x004EABC2 / 0x004EAF10 stay split_unknown with the same
  spelling counts (their binders 0x004EAAD0 / 0x004EAE1E / 0x004EDD13 keep stand-in spellings).
- **F-WH4B-AF-2.** The only call respell available without a mode-class header is the cast of the stand-in `mode + off` to
  CAnimFilterOf2Groups* with a qualified call of the implicit destructor. It does not reproduce retail: VC7.1 expands the implicit
  ~CAnimFilterOf2Groups inline (with an EH frame) where retail calls 0x00739DD0 (DIFFER 63 v 48 and 55 v 40 x 3). It is also the cast pattern
  of the RN568-4 pulls. Held; drafts kept in drafts/; route F-WN4A-3.

## Run dir batches/N1 (land_scripted; 8 rows, 8 one-row units; RESULTS.tsv verdict ACCEPT x 8)
No header edit, no co-rows. Five edited tests (tests/0042da10, 0042da50, 0042da60, 0042da70, 0042daa0 `_test.cpp`): each links the row's
member and calls it qualified on a zero-filled object of the header class. 0x0042DA70 / 0x0042DAA0 had to change (their HEAD tests
linked the old stand-in symbols: LINK_FAIL on the probe); the other three replace standalone HEAD tests. 0x0042DA10's test prints the
catalog PassPattern `OK_0x0042da10` (my first draft printed PASS_ and failed vland's behaviour check; fixed and re-graded:
evidence/vland/vland_0042da10_testfix.txt). The HEAD tests of 0x00454993 / 0x004EABC2 / 0x004EAF10 are standalone and unchanged (D-WN4A-1).
orig/ cmp-equal to the working tree (evidence/orig_cmp.txt); head/payload.json is runpair's recheck.py payload.
Gates (batches/N1/evidence/):
- **vland --recheck-landed HEAD v new** (vland/vland_N1{h,n}.txt): MATCH x 5 + RELOCATION_MATCH x 3 on both sides; behaviour PASS on both
  sides except 0x0042DA10 new, which reads FAIL in vland_N1n.txt / strict_N1n.txt (my first test printed the wrong PassPattern); its
  re-grades with the fixed tests/0042da10_test.cpp are vland/vland_0042da10_testfix.txt (MATCH PASS) and vland/strict_0042da10_testfix.txt
  (strict, MATCH PASS). Each new self = its `// Leaf:` and is defined by the new object (SUMMARY.txt `defined=[..]`).
- **strict r449d** (vland/strict_N1{h,n}.txt): HEAD HEADER_POLICY x 3 (0042da50, 0042da60, 00454993) + PASS x 5 -> new PASS x 8 (0x0042DA10's
  new PASS from strict_0042da10_testfix.txt; the header verdict there was never in question, only the behaviour string).
- **leaf compare** (objcmp/, SUMMARY.txt): RAW_EQUAL + RELOC_OFFSETS_EQUAL on all 8 (13, 5, 5, 3, 3, 31, 35, 35 bytes). `.drectve` equal on 6;
  004eabc2 / 004eaf10 gain the /alternatename line of the declaration-only __destroy_aux (D-WN4A-2, NF531-1 checked).
- **pk_all --leaf** on every new and HEAD object (pk/): 0 NEQ; `# leaf` = each self. Gained copies: ??0CDefString@@QAE@XZ (0042da10) EQ at
  its table address 0x0042D9D0, leafref n / reach n; the _M_clear objects' std helpers (_Destroy, __destroy, deallocate, ??0__false_type)
  NOADDR, leafref n / reach n (R524-1), as the landed 0x004DF9CC.
- **name_gate like for like** (name_gate/): PASS on the six F-WN3A-3 rows (from FAIL 1 / 2 / 2 / FAIL / 1 / 2); the _M_clear rows FAIL(4) ->
  FAIL(2) (their selves are still split by the other binders: F-WN4A-1). Not worse anywhere.
- **laymove r3** (layout/laymove.tsv, 12 numeric lines): SAME_OFFSET for CDefClassBase 37 = 37 (x2), CHitLocationsDef HitLocations 40 = 40
  and sizeof 52 = 52, the _M_clear rows' _M_start 0 / _M_finish 4; 4 sizeof DIFF lines on truncated stand-ins (struct T 1 v 37, AutoTinyActiveFile
  8 v 12): NF531-2, D-WN4A-4.
- **definer link with planted control** (link_N1_expected.txt written first, link_N1.txt, link_N1plant.txt): HEAD 2 duplicates (the two
  shared stand-in selves), new 0; plant (second copy of 0042da50's object): HEAD 3, new exactly 1 (the planted strong
  ?GetPSubDefInfo@CDefClassBase@@UAE...). No landed row outside the run has a self the new objects define. ??_7 / ??_G definer sets:
  the new objects define none (VTDEF_EQUAL 0 / 0).
- **callee pairs** (callee/, callee_abs.txt): differential: only the two AutoTiny -> __destroy_aux respells; absolute: every new pair is
  its target's self in the dry-run records.
- **table** (TABLE_CHANGES.tsv: 2 deletes; HAND_TABLE_CHANGES.tsv: 6 slot adds; apply_table --dry: {'delete': 2} / {'add': 6}, misses 0,
  multi-target 21 -> 21). The rows' other leaf pairs are already tabled under other witnesses (NF517).
- **hash-keyed lists** (hash_lists.txt): no row_sha1 of the eight HEAD sources is in any list.
- **T3** (T3_SCAN.txt, every column, rows + every HEAD / new relocation target + the HAND witness / vftable): five lines. Close nf324
  0x0042DA10 / 0x0042DAA0 / 0x00454993 (this unit is the port each asks for); pull and restore nf303 0x00431F10 / 0x00454886 (targets of
  0x00454993, spelling unchanged). The lander's holds stage will name those three rows until their nf324 lines are closed.
- **new-spelling census** (newspelling_census.txt): no landed source defines any of the eight new selves (unqualified in-class bodies
  included); the hits are other classes (CParentDefClassBase::IsParentDef, other defs' Copy) and the HEAD rows themselves.
- **land_check** screen (run dir and the hand-back folder minus work/) + results by import (no git): OK (land_check_shape.txt).
- **Queues**: no HOLDS.tsv / HEADER_QUEUE.tsv / NAME_FIXES_QUEUE.tsv line names the eight rows. HEADER_QUEUE line 290 (F-WH4B-AF-2) stays
  open: F-WN4A-3 has the finding.

## For the coordinator
- Apply TABLE_CHANGES (the two deletes) with 0x004EABC2 / 0x004EAF10 and HAND_TABLE_CHANGES (six adds) with the six F-WN3A-3 rows (each
  HAND line names its row; apply a line only with its row). relabel.tsv: two catalog lines (the _M_clear rows).
- No header changes, so no includer regrades. Locks released at the end (LOCKS.txt).
- The wfn3 hand-back FOLLOWUPS F-WN3A-3 is answered in full by N1; F-WN3A-4 in part (0x004EABC2 / 0x004EAF10 and the two AutoTiny table
  lines); the rest is F-WN4A-1.
- Operations note: one `sleep 1` ran early in the session (a status check), against the no-sleep rule; nothing depended on it.
- work/ keeps wd_N1h / wd_N1n (the graded objects, 0.8 MB) and the one tracker sandbox work/trk/N1 (rec.json); every other compile dir
  and the rsroot sandbox were cleaned.
