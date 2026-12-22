# FableTLC roadmap (single source of truth for "what's done / in flight / next")

Updated 2026-12-22. Checklists only. `[x]` = done with evidence, `[ ]` = open, "(verify)" = status
unconfirmed. Numbers come from `rebuild/COVERAGE.md` (dashboard generated 2026-08-28). Resume
instructions live in `docs/HANDOFF.md`; long history in `docs/journal/HANDOFF_ARCHIVE.md`.
Superseded inputs: `docs/journal/2026-09/{PLAN_pre-roadmap,BACKLOG_pre-roadmap,ACTIVE_TASK_LIST}.md`.

## Linking and building the game (owner priority, 2026-12-22)

Measured on the trial link of 2026-12-22 (snapshot 60702875d4, 55,599 objects, all compile; data and method in
`rebuild/candidates/manual/naming/link_first/probe/README.md`). 16,008 names are unresolved. The two generated alias tables
cover 10,457 of them; 5,551 remain. "Build-only" = a generated link input; no row changes and no name in the repo depends on it.

| # | what blocks the link | size | needs | build-only input enough? | who |
|---|---|---|---|---|---|
| 1 | One function, different spellings at caller and definition | 7,797 names | naming kits; the alias table covers all but 81 | yes, to link; the kits make it permanent | A and B |
| 2 | Calls that link but reach the wrong function | 1,864 pairs | naming / strong-copy kits; the linker does not report these and an alias cannot fix them | no (only a rename in object copies) | A and B |
| 3 | One name on several addresses | 198 names (384 on 12-19) | naming kits | no | A and B |
| 4 | One function defined in several objects | 2,907 names in 7,393 objects; 2,330 have only byte-identical copies, 577 a copy that differs | merge the rows into units, or make the extra copy a declaration | yes where identical (keep one copy); the 577 need a look | nobody |
| 5 | Global data without a definition | 1,605 names at 1,274 addresses, and 62 more data names with no table | a generated data source: types from the PDB layouts, first values and pointers from the user's own exe at build time (never committed) | yes | nobody |
| 6 | Virtual-table slots with a placeholder name | 1,287 after the alias table | read the slot's address from the retail table (`vft_alias.py` does the classes it can match) | yes | nobody |
| 7 | Functions named only by compiler-made code (deleting destructors 759, tables 658, other helpers 446, static start-up 50) | 1,913 | read the call targets from the retail bytes of that code | yes | nobody |
| 8 | File-private names used from another file | 125 after the alias table; 121 have no definition, mostly data | with 5 | yes | nobody |
| 9 | System libraries | **done 2026-12-22**: 463 of 482 names resolve (306 of 310 imports, 148 of 162 C runtime names, 9 of 10 others); 14 of the 19 refused are vendor code or wrong rows | `lane_tools/link_first/gen/` (import libraries from retail's table, checked both ways; a test link gives exactly retail's 422 imports). Wrong rows it found: `link_first/LINK_ROWBUGS.tsv` | yes | A |
| 10 | Start-up and the rest of the file | - | entry point 0x00401067 and the C runtime start-up, order of the static constructors, resources (`.rsrc`: icon, version, two named types), what the 138 KB `_PDATA` section holds | partly | nobody |

- **Real linker run of this snapshot (finished 2026-12-22 13:31, rc 0, 3 h 16 min):** 5,318 names unresolved with the two old alias tables and six libraries (5,707 on 12-18). The count from the name lists said 5,325; the 7 more are GUIDs that `uuid.lib` has. So the name lists are a safe way to count.
- **Since then (same snapshot, 2026-12-22 14:20):** 3,438 names open: 1,842 data, 1,596 others. `link_first/gen/gen_cut.py` makes build-only copies of the objects in which a name with a home row keeps only that row's definition, aliases the names whose every readable use means one landed row (with a second fact where a use that cannot be read stays), and writes 2,121 class tables that no object has right from the user's exe. `check_link.py` plays that link; on the inputs of the real run above it names the same supplier for all 128,367 functions and tables, and its open list differs only by the 99 names that the newer libraries resolve and 14 that it refuses or does not list although a library has them. A real run of the cut objects is still to do (40 objects done: as expected).
- **Played link of the same snapshot, build copies only (2026-12-22 17:20): 827 names open** (3,438 before the data step, 1,898 after it). `gen_cut.py` gives the 1,387 rows that share 253 names one generated name each (`__lkfn_<address>`; owner: "Sure") and makes 3,486 functions whose copies differ private to their object. This is a workaround for the build: the shared names still need real names, because a use whose retail address cannot be read, and any modded caller, finds nobody. Open by reason: 300 data, 181 no address, 153 copies that differ only, 89 contradictions, 55 shifted, 32 shared or library, 17 private.
- **The same played link with the DirectShow base classes (2026-12-22 18:35): 801 names open.** `gen_vendor_objs.py --stubs` builds `renbase.obj`, `amfilter.obj` and `ctlutil.obj` from the DirectX SDK sources (strmbase, Summer 2004); each of the 47 landed stubs matches retail before an object is written, and the objects are cut to these names. That is 26 fewer in total. Still open in this part: `??_GCPosPassThru`, `??_GCRendererPosPassThru` (their stubs are not on the list yet) and `_IID_IPinFlowControl`. Class tables written from the exe 2,416, open 189. Limit as before: played link of the snapshot 60702875d4; the real linker only on small sets (`test_vendor.py --cut`, `test_cut.py`).
- **Global data (same snapshot):** `link_first/gen/gen_data.py` builds one object from the user's exe with 1,236 global variables and tables that no object defines, at retail's distances and with its first values, and aliases 304 more names; 302 data names stay open with a reason each. `check_data.py` compares it with retail (17,125 uses, 0 errors) and `test_data.py` runs the real linker on 635 objects with it. Rows with a wrong constant: `rebuild/candidates/manual/naming/link_first/DATA_VALUES.tsv` (41 entries).
- **Wrong call targets (2026-12-22): 29 places in 26 rows** where landed code uses a name of another address (`rebuild/candidates/manual/naming/link_first/CALL_TARGETS.tsv`), found by comparing all 413,430 references of the landed rows with retail. New ones stop at gate step 4c.
- **The open names are not the distance to a correct link.** Of the uses whose retail address is known, 429 still reach another row and 428 a function that is no row (17:20; 680 and 796 before the generated names); the linker reports none of these. 27,942 functions and tables stay defined more than once because no row is their home; 3,555 of them have copies with different bytes, so there the object order still decides, and 274 names would give LNK2005 (198 that several rows claim, the rest without a home).
- **What the cut shows about the rows:** 253 names are the self name of several rows (1,387 rows), and 1,238 open or stand-in names mean a row that has no name of its own to bind to. 695 rows block something in the link that way; they are the naming work to do first (`rebuild/candidates/manual/naming/link_first/LINK_OWN_NAMES.tsv`). 2,445 class tables are right in no object (`rebuild/candidates/manual/naming/link_first/LINK_TABLES.tsv`: the closest object and its first wrong slot); 322 of them have a slot that cannot be named yet.
- **The linker keeps the first copy of a function or table, always** (47,347 of 47,347 names). Of the 2,501 functions with one home row whose copies differ, 1,365 (55%) get a copy that is not the home's in address order (the probe's) and 979 (39%) in catalog order. The same for tables: 2,444 of 4,894 class tables have no right copy in any object, 643 a wrong one first. The linker reports none of this. So the link input must leave out every copy that is not the home's; the order then matters only for names without a home.
- Naming moves rows 1 to 3 only. Rows 4 to 10 hardly changed between 12-19 and 12-22, because no kit works on them.
- [ ] Generators for 5, 6, 7 and 9, each checked against retail addresses (owner go-ahead 2026-12-22). 9 is done; 6 and 7 are counted and have their aliases; next the cut of copies that are not the home's, class tables written from the user's exe at build time, then 5 and 8.
- [ ] Fix the wrong rows of `rebuild/candidates/manual/naming/link_first/LINK_ROWBUGS.tsv` (the linker does not report most of them).
- [ ] First complete link: rows 1 and 5 to 9 from generated inputs, duplicates by keeping the home copy.
- [ ] Row 10, then the first start of the linked game.
- [ ] Rows 2, 3 and 4 to zero, so that the link needs no generated names.

## Current focus (2026-09)

- [x] 2026-12-08 Account A: tier 1 of the referenced queue is finished: all 530 `?Alloc` factories landed (BEH 311, DEF 219; plus 75 "other" rows), with 1,136 naming respells / ports along the way; agree_pdb 34,130. Journal `docs/journal/2026-12/2026-12-08_tier1_close_and_stop.md`.
- [ ] 2026-12-12 **Codex pass 32, C32X (stopped for usage):** 104 of 216 rows have a landed source (`batches/2026-12-1[12]_landing_c32x_*`); open rows and units in `pending/2026-12-11_codex_pass32_return/c32x/` (STATUS / HELD / UNITS). Next: the s4ai NAME_FIXES in-place run, S3, the RECOMPUTE units, REWORK:00aeb990, then the rows that do not byte-match (HANDOFF top line).
- [ ] 2026-12-11 **Codex pass 32 return:** 217 headers landed (equivalence 0 of 58,410); rows on repo tools: 188 of 210 byte-match, 104 also pass a repo-contract test. Bucket A: 44 landed (C32V 26: `batches/2026-12-11_landing_c32v_*`; C32W 17 new rows plus the baked 0x0099A410 replaced, after porting 36 strong definers onto header inlines: `batches/2026-12-11_landing_c32w_*`), 60 open (`pending/2026-12-11_codex_pass32_return/c32w/AGENT_HELD.tsv`). Next: C32X on the 60, then buckets B (test port, 62), C (no test, 22), D (22).
- [ ] 2026-12-10 **Codex pass 32: every remaining non-matching function** (216 rows, 247,021 B: 199 UNMATCHED, 2 FIX leftovers 0x00BDC510 / 0x00BF4570, 11 Tier-1b, 4 baked_address), all claims released to it (`rebuild/candidates/manual/pending/2026-12-10_codex_pass32/README.md`). Land its return when the owner brings it back.
- [x] 2026-12-10 FIX campaign: 25 of the 27 landed rows that had stopped byte-matching re-authored and landed (FIX1..FIX9, FAB1 / FAB2; `pending/2026-12-10_fix_nonmatching/FIX_STATUS.tsv`); the other two are in Codex pass 32.
- [x] 2026-12-08 Tier 1b: 172 of 183 POOL_T1B rows landed; the 11 held rows (`pending/2026-12-08_t1b1*_held`) went to Codex pass 32 on 2026-12-10. Was: 2026-12-08 Tier 1b: 71 of 183 rows unlanded (`pending/2026-12-06_alloc_factories/POOL_T1B.tsv`: quest scripts + 6 CWorld). Open naming lines `PRIORITY beh67` / `def57` (NAME_FIXES_QUEUE.tsv); held runs `held_beh66_uPS`, `held_def56_tb`.
- [x] 2026-12-08 Account B b1208 hand-authoring (two Opus agents, pools A / B; a Fable agent for rows escalated at 50 grades): 70 rows matched and landed in 35 `batches/2026-12-08_landing_acctB_b12*` batches. Agents stopped by the owner; nothing relaunched. Journal `docs/journal/2026-12/2026-12-08_b1208_hand_authoring.md`.
- [x] 2026-12-09 Owner ruling: interior rows count through their landed parent (grade `interior_of_parent`, `rebuild/manifest/interior_rows.tsv`, 35 rows; stand-ins 0x009F5DE9 / 0x00A446F4 retired).
- [x] 2026-12-09 Account B B13 (closest rows, two Opus hand-authoring agents, not relaunched): 17 rows landed in `batches/2026-12-09_landing_acctB_b13*`. Journal `docs/journal/2026-12/2026-12-09_b13_hand_authoring.md`.
- [ ] B13 leftovers (`pending/2026-12-09_b_authoring/escalated/`):
  - escalated 0x00671600, 0x0070E2A0;
  - blocked 0x00698170;
  - held for object mode 0x00507070;
  - open 0x00837570, 0x00C461E0.
- [ ] Account B b1208 leftovers (`pending/2026-12-08_b_authoring/`, one folder per row with the best source, overlay and notes; STATUS_A / STATUS_B.tsv):
  - 21 working rows; near misses: 0x00507070 1432v1432, 0x00C0B570 435v435, 0x00BCEE20 351v351, 0x006BB390 259v265, 0x00C72D00 258v256.
  - 0x00D886B0 landed 2026-12-09 (`/d2inlT23`, batch `_acctB_b13a1b`).
  - Held for object mode: 0x00DDD430, 0x00CF4EC0, 0x00DA8BF0, 0x00DAADD0.
  - 0x00A7A0A0 needs evidence (advisor ruling 2026-12-08).
  - Done after the stop: 0x0082AFA0 and 0x00C298D0 landed once A's naming runs (NFB1 / NFB15) freed them.
- [x] 2026-12-02 Account B graded the 50 closest parked rows and landed four. Forty-two additional primary bodies match and remain held. One address falls inside another function, and three still differ. [Results](../rebuild/candidates/manual/pending/2026-12-02_park50/RESULTS.tsv)

- [x] 2026-11-03 Chunks 733-737 + landing rounds e-h + inline revisits 2-3: 46,554 / 49,564 (93.927%), 56.019% of function bytes; `// Revisit: inline-depth` rows 129 -> 65 (records `batches/2026-11-03_landing_e` .. `_landing_h`, `_inline_revisit2/3`; resume from `docs/HANDOFF.md`).
- [ ] 2026-11-03 The 65 remaining inline-depth rows: retail's out-of-line CScriptThing copy/dtor inside inline-expanded special members (16+ rows), UI Pointer ctors, ~CTimer, dead-branch rows (`docs/pipeline/INLINE_DEPTH_REVISIT.md`).
- [ ] 2026-11-03 Owner input needed: `cvdump` of Ego_r.pdb / FableWin.pdb for NUISystem::CUIScreenUnitConverter::BackBufferWidth / BackBufferHeight access (chunk 733's two rows and the landed `@@2` binders wait on it).
- [ ] 2026-11-03 Parked chunk rows with drafts: 734 (PreparePrimitivesForEngine, AutoLoadRespawn, LoadQuestsFromFile, Init), 735 (AddAbilityToList(PC), OpenInventoryInternalPC), 736 (SetUpRegions; the two LoadFromFile rows never attempted), 737 (both PreparePrimitives; 0x00B087C0's test needs a compile fix).
- [x] 2026-11-01 Never-attempted pool (2,881 rows) analysed and cut: 1,456 authorable + 69 landed-twins + 169 re-attemptable skipped rows in 170 proposed chunks (`pending/never_attempted/`, `chunk_pool/analyze_never.py`); 615 funclets wait for parents, 157 vendor rows, 84 retail_asm candidates, 273 tiny stubs, 47 fragments.
- [x] 2026-11-01 Naming wave 13 (314 rows, 11 family commits, 4 owner decisions scoped in `naming/2026-11-01_wave13/DECISIONS_W13.tsv`); lane rebuilt in the surviving scratch with the VS 2003 libs + LZO. Next: land chunk 651, decide the four wave 13 items, wave 14.
- [x] 2026-10-29 Chunks 561-573 + naming waves 5-8 + ChatGPT pass 9 (157 rows) landed; coverage 51,636 / 57,267 known (90.2%); resume from `docs/journal/2026-10/2026-10-29_HANDOFF.md`. Next: large-row chunks from the released pass 9 pool (quest-script rows 14/15), naming wave 9 (135 queued fixes), near misses 0x00919AE0 / 0x00E29B20.
- [x] 2026-10-13 Grade batches `rebuild/candidates/manual/batches/2026-10-13_linux_b1/` `_b2/`, `_b3/` and `_b4/` with `verify_and_land.py`: 118/122 landed byte-exact under the Wine lane — `docs/journal/2026-10/LINUX_CONTAINER_LANE_2026-10-13.md`
- [x] 2026-10-13 Batch 5 compile-as-you-go in the Linux lane: 58/71 landed (`rebuild/candidates/manual/batches/2026-10-13_linux_b5/README.md`); 13 instruction-order DIFFERs ledgered
- [x] 2026-10-13 Family landing in the Linux lane: 2,800/2,832 rows from 67 opcode-skeleton families (`rebuild/candidates/manual/batches/2026-10-13_linux_f*/`, tooling `tools/decomp_pipeline/families/`); plus the 179-row CCharString-literal family (`_b6n/`). Catalog 21,786 byte-exact entries (44.0%)
- [x] 2026-10-13 Family waves 5–22 (128/256/512-byte rescans, `tools/decomp_pipeline/families/fam.py` templates `w*`/`w256_*`/`w512_*`): 5028/5165 rows from 240 families (`rebuild/candidates/manual/batches/2026-10-13_linux_g*/`, `_h*/`). Lander sweep now includes `/EHsc` (tried first for EH-prologue bodies). Wave 23 (2026-10-14): 338 hand-authored EH-framed bodies (`_eh1..32/`), 508 funclets (`_funclets7..37/`), 1,966 rows from 58 hand-authoring chunks (`_hand00..57/`: agent chunks under the one-agent rule plus the coordinator's own; wave 24 parts 1–12 = chunks 24–57, 1,153 rows). Catalog 29,669 (59.9%). Next: the 0x00C0xxxx EH set is exhausted (every remaining body is parked); the parked list (~52 bodies of the 0x00C0xxxx module (`$S/w23/next.py`; 390+ bytes each), then the parked list (`$S/w23/parked_notes.txt`, ~48 bodies, mostly DDK scheduling / register colouring / the sibling-scope frame-slot gap) on the Windows RTM compiler
- [ ] Family landing, next: re-run `families/funclets.py` after every wave that lands EH-framed parents (258 of the 694 EH-framed functions and ~863 funclets remain; ~175 open EH parents are hand-authorable one-offs in the 0x00C09000.. module, the rest are parked DDK-vs-RTM scheduling nits and LTCG register-argument shapes); the delegated hand-authoring pool (`$S/w22/chunkNN.tsv`, 4,785 class-labelled 17–96-byte rows, 40 per agent: chunks 00–57, 59, 60 landed (2,029 rows); wave 25 (Opus 5.5 agents author, the Fable 5.1 session lands): chunks 58, 61–111, ledger chunks 901–904 and three retry batches landed (catalog 31,659 = 63.9%), chunks 112–118 in flight, 119–124 prepared; the 17–96-byte class pool is spent, the fleet now works the 97–160-byte band (2,510 rows) then 161–256 (1,971); ~124 parked rows wait in `rebuild/candidates/manual/pending/*/differ/` and 6 ledger rows in `SKIPPED_ROWS.tsv` (`docs/pipeline/FABLE_LANDING_QUEUE.md`); cut with `lane_tools/chunk_pool/mkchunk.py`); the ≤16-byte tail (~250 one-off rows left after `wtiny4`; the synthesisers are exhausted at two bodies per shape); the list copy constructors F135 (8) differ only in the position of one load -- re-grade on the Windows box; the remaining 5–8 body shapes of the 512-byte scan (tree copy constructors F140/F142, vector erase-range with virtual destructors F126/F133, list range constructor F135, scalar deleting destructors F141/F152/F132/F222, string-key tree insert F343); **on the Windows box, re-grade the parked families with the RTM 13.10.3077 compiler at `D:\Tools\vc71`** -- the lane only has the DDK 13.10.4035 and the parked diffs are all register-assignment / jump-threading / store-scheduling details: the retail vector grow-and-insert cluster F12/F15/F20/F29/F39/F78 (~140), script `Main` F3 (163), vtable-last constructors F8 (76), map FindNode over string and long keys F30/F83 (27), make_heap F136, equal_range F131, implicit operator= F128, Array_Initialize F84, erase-copy F129, copy_backward/copy with induction-variable elimination F33/F143/F144 (31), lazy list push_back F26, CTriangleList factory F35; parked with evidence in `docs/journal/FINDINGS_LOG.md`: StdSet insert over string keys F72 (11), script factory F5 (119), `_Insert_n` for 8-byte elements F87 (10), AddEngineComponent F24 (20), AI state-group TC hooks F67 (12), two-level CVectorMap lookup F88 (10), tree erase-by-key F74 (11), persist TransferFloat F64 (12), persist forwarders F33 (24), script callback `Fire` F30 (26), FindFirstBone F9 (57)
- [ ] Unreferenced distinct code, deferred (owner, 2026-12-18: "You can leave them out then for now"). The MC1 inventory of 2026-12-18 (function_partition run at 3030fe716b) finds 44,956 real functions (922 KB) in `.text` that nothing in the image reaches: 23,198 are byte-identical to landed functions (not to be landed, HANDOFF 2026-12-04) and 21,758 are distinct (700 KB, about 7 % of the code bytes, including the forwarders below). They do not affect linking or running; only a byte-identical executable needs them. The dashboard's known-function total does not include them. Optional final campaign: symbol map over the new addresses first, then authoring.
- [ ] Unlisted forwarder bodies (2026-12-15, N1_FWD_SCAN): an unverified estimate of ~1,060 aligned 5-byte `jmp` bodies with no manifest line (1,057 unreferenced, 773 jump to a landed self: ~CCombatActionBase 171, GetPItem 77, ~CCharString 59, ~CBaseClassNonCopyable 35, ...), mostly out-of-line inline-destructor copies between a class ctor and its `??_G`; not a floor: the scan misses unaligned packed bodies but also counts false positives (tail-call ends such as 0x00C20800 inside ~CSoundEvent, and starts inside an instruction such as 0x009F0100), so each candidate needs a disassembly check. Coverage work after PLAN3, not naming; up to about 2% on the known-function total. Placement rule in `chunk_pool/EXTRA_RULES.md` ("Forwarder placement"); list in `rebuild/candidates/manual/pending/2026-12-15_plan3/N1_FWD_SCAN/`
- [ ] Open family DIFFERs: F15 (76 rows, two-member ctor then vtable), F73 (14, `??_G` with member dtor + intermediate vtable), F148 (9, forwarder that is not tail-called), F98/F145/F114 stragglers — `docs/journal/FINDINGS_LOG.md` 2026-10-13
- [ ] 2026-10-13 Add the `#pragma optimize("gsy",off)` + `("s",on)` pair (size, no global optimisation, frame pointers kept) to the lander's PRAGMAS sweep: it is what five `__stdcall` thunks in b5 needed and other unoptimised-TU bodies will too
- [ ] 2026-10-13 Canonical refresh on the Windows box (`tools/bootstrap_rebuild_tree.py`, then `write_decomp_dashboard.py` + `update_readme_progress.py`) so the compile-gate ledger and README counts include the ~3,150 rows landed from the Linux lane (catalog 21,786)
- [ ] 2026-10-13 Four open DIFFERs from those batches (0049d8c0 EventIsWorldEvent 23v23, 00a371c0 AllocateClass 40v42, 005d8e90 GetInventoryOwner 42v43, 009959f0 WriteString 46v46): instruction-order-only misses, shapes and diffs in each batch README
- [ ] 2026-10-13 Promote `CRetailVector<T>` / `CRetailList<T>` (retail STL with iterator objects, see `docs/pipeline/GOTCHAS.md`) into a shared `rebuild/include/` header and have `gen_class_headers.py` emit them for container members
- [ ] Typed shared headers: 2026-09-07 `--all-trusted --compile-check` = 957 compiling headers (257 quarantined); automatic passes plus the parity-gated manual tail have retyped 651 landed TUs onto PDB-named headers (162 manual conversions across thirty-three checkpoints). `VTABLE_TYPED` (37→0), `VIRTUAL_THIS` (54→0), non-source-failure `PARITY_CHANGED` (7→0), `BEHAV_FAIL` (8→0), source-failure `PARITY_CHANGED` (43→0), and `AMBIG_ALIGN` (10→0) are closed. The final source-failure pass recovered eleven byte-parity-preserving interface, creature-action, layout-access, and state-wrapper functions; the ambiguous-alignment review recovered four and reclassified six — `tools/decomp_pipeline/`
- [x] 2026-09-07 Aeon's 12 new Lua ports ingested (20 packages, 71 scripts; foundation audit 15/18) — `docs/scripts/AEON_LUA_PORTS.md`
- [ ] Port the 12 FSE 6.9.26 bindings LUAGameflow needs into ForgeFSE-retail-shadow; add package→native-name aliases so the new seeds correlate (8/20 today) — `docs/scripts/AEON_LUA_PORTS.md`
- [ ] Keep the parity crawl moving from `work/crawl_batch155` (ledger 5,693; catalog 18,631 landed) — `docs/pipeline/FULL_DECOMP.md`
- [ ] Live-test ForgeFSE-retail-shadow branch `feat/upstream-fse-2026-09-02` (commit `3f417ee`) in-game: CreateThread script + region unload — user-driven, needs Fable open
- [ ] Merge `feat/script-recovery-marathon` into `main` once CI (`docs-consistency`) is green on the branch

## (a) Repo health & public presentation — `CONTRIBUTING.md`, `docs/ARCHITECTURE.md`

- [x] 2026-09-07 `main` fast-forwarded to include 519 commits and pushed to the public repository
- [x] 2026-09-07 22 agent branches archived as `archive/*` tags (24 tags total)
- [x] 2026-09-07 root scratch files + the `CON` file removed; `LICENSE`, `CONTRIBUTING.md`, CI (`docs-consistency`) added
- [x] 2026-09-07 docs restructured into `ARCHITECTURE.md`, `BUILDING.md`, `engine/`, `formats/`, `pipeline/`, `scripts/`, `journal/`, `modding/`
- [x] 2026-09-07 `docs/ROADMAP.md` + one-page `docs/HANDOFF.md` written (this file)
- [x] 2026-09-07 `docs_reorg.py --check-links --check-root` clean; `update_readme_progress.py --check` clean; both run in CI (`.github/workflows/docs-consistency.yml`)
- [x] 2026-09-07 `rebuild/COVERAGE.md` regenerated with genuine-C++ / asm-bake / readability rows; README rows generated from it
- [x] 2026-09-07 all 56 FINDINGS_LOG entries re-homed into reference docs (Verified facts sections; new `engine/CUTSCENES.md`); `--check-findings` now runs in CI
- [x] 2026-09-07 doc families merged: `formats/SAVE.md` (8→1), `formats/BIG.md` (3→1), `formats/MESH.md` (4→1), `engine/QUEST_CARDS.md` (5→1), `engine/NAVIGATION.md` (2→1); sources left as 3-line stubs
- [x] 2026-09-07 remaining families merged: `formats/{ANIM,TEXTURE,TEXT,AUDIO,DEFS}.md`, `engine/{HERO_APPEARANCE,INPUT,GAME_ENTRY_PATHS,QUEST_SCRIPTS}.md` (sources are 3-line stubs; INDEX lists both)
- [ ] Turn `rebuild/build_candidates.ps1` (130k lines of PowerShell objects) into a TSV + small driver
- [ ] Prune superseded intake drafts: 600/1,066 `rebuild/candidates/snapshots` and 604/1,079 `lift/reports/*/code` files have a landed reconstruction at their address (counted 2026-09-07). Needs the manifest/status generators to stop counting them first (`agent_candidates`, `agent_source_path`)
- [x] 2026-09-07 FQT + Fable-2 scene-import one-offs (21 scripts) moved to `tools/archive/` with a README
- [x] 2026-09-07 hidden scheduled tasks documented in `docs/BUILDING.md` (Background automation) with the disable command

## (b) Symbols & types — `docs/pipeline/SYMBOLS.md`, `docs/pipeline/NAMING_STRAGGLERS.md`

- [x] Ghidra 12.1 import + RTTI pass; PDB two-binary symbol port (FableWin.pdb / Ego_r.pdb donors)
- [x] BSim names applied; RTTI vtable-slot force port (`ghidra_out/labels_rtti_port.tsv`)
- [x] 100% mechanically named (49,568/49,568); 99.2% accepted naming quality; 40 names in review tail
- [x] FSE manifest corrected to 933 functions and propagated to FableForge
- [x] FSE address map (`refs/script_recovery/fse_address_name_map.json`, 80 addrs, 63 manifest clashes) wired into readiness analyzer
- [x] 2026-09-07 typed shared headers `rebuild/include/engine/`: 957 compiling headers from the PDB layouts, per-header compile check, quarantine on donor/retail conflict
- [x] 2026-09-07 automatic and manual parity-gated retyping applied to 638 landed TUs; `VTABLE_TYPED`, `VIRTUAL_THIS`, non-source-failure `PARITY_CHANGED`, and `BEHAV_FAIL` tails closed (see Current focus for the active source-failure parity lane)
- [ ] Bulk `.gdt` import of donor struct layouts into the Ghidra DB (open)
- [ ] Retail layout rule for `gen_class_headers.py`: a std vector/CArray/map/set/CVectorMap is 4 bytes smaller in retail than in Ego_r.pdb, a std::list is 8 bytes smaller (head only), a retail vector is `{first,last,end}`; shift members by 4 per vector-like and 8 per list preceding them (verified on CTCVillage, CPlayer, CTCHeroStats, CBankFile, CTCInventory, CTCInventoryTrade, CNavigatorManager, CQuestManager, CTCCombat, CClassFactory, CTCTurncoat, CTCCreatureGroupBoastingCrowd) — `rebuild/candidates/manual/batches/2026-10-13_linux_b4/README.md`
- [ ] 2026-10-29 Polymorphic retail hierarchies in the shared headers: `gen_class_headers.py` flattens every vptr into a data member, so landed rows model polymorphic bases locally (1,165 files declare a local `CDefClassBase`, 1,136 a local `CIVCountedPointeeBase`/`CResource`/`CDefPointeeBase`). First retail opt-in: `FABLE_RETAIL_DEF_CLASS_BASE` in `engine/CDefClassBase.h` / `CDefPointeeBase.h` / `CResource.h` / `CIVCountedPointeeBase.h` (25 retail vtable slots; chunk 577 rows 0x00D34D40 / 0x00E54AA0 use it). Second: `FABLE_RETAIL_SUSPENDABLE_PROCESS` in `engine/CSpawnedFuncBase.h` / `CASuspendableProcess.h` plus the new `CSuspendableProcessMicrothread.h` / `CBaseClassNonCopyable.h` / `CBaseClass.h` (chunk 578; 351 landed files model CSpawnedFuncBase locally, 1,816 a local CBaseClass). Wave 1 (2026-10-30, `rebuild/candidates/manual/headers/2026-10-29_retail_models_wave1/`): 613 rows migrated, 12 NScript/def headers added (`FABLE_RETAIL_NSCRIPT`), CDefClassBase corrected to 0x25 packed. Wave 2 (2026-10-30, `.../2026-10-30_retail_models_wave2/`): 711 rows, CParentDefClassBase retail branch, CDefPointer.h, CIVCountedPointeeBase AddRef/Release. Wave 3 (2026-10-30, `.../2026-10-30_retail_models_wave3/`): 838 CBaseClass rows; def-chain copy members settled as out-of-line declarations. Wave 4 (2026-10-30, `.../2026-10-30_retail_models_wave4/`): 1,228 rows (CGSI 636, CBaseClass 591, PDCB 41, DCB 12). Wave 5 (2026-10-30, `.../2026-10-30_retail_models_wave5/`): 1,103 rows; CBaseObject, the CScriptGameResourceObject chain, CIsThingConscious and CSpawnedFunc<T> headers. Naming wave 10 applied the respellings (543 rows). Wave 6 (2026-10-30, `.../2026-10-30_retail_models_wave6/`): 1,481 rows, CScriptBase/CLevelScriptBase 1,248; GRO inlining rule found. Wave 7 (2026-10-30, `.../2026-10-30_retail_models_wave7/`): 1,667 rows (CScriptThing 1,462, CEntityScriptBase 829, CLevelScriptBase<T> typing 180); both NScript base ctors proven inline. Wave 8 (2026-10-30, `.../2026-10-30_retail_models_wave8/`): 1,384 rows; new CActiveEntityScriptBase.h / CActiveEntityScript<T>.h. Naming wave 11 applied 173 rows (2026-10-30, `rebuild/candidates/manual/naming/2026-10-30_wave11/`). Naming wave 12 applied 357 rows (2026-10-31, `rebuild/candidates/manual/naming/2026-10-31_wave12/`; 10 owner decisions in DECISIONS_W12.tsv, 30 deferred families). Wave 9 (2026-10-30, `.../2026-10-30_retail_models_wave9/`): 1,578 rows; new shared `engine/CCountedPointer.h` (dtor vs ReleaseData told apart by zeroing order), CPlayerManager const path via PeekPlayerManager() const. Remaining local models: CCountedPointer 2,843 (1,317 already proven for wave 10 in cp_deferred.tsv), CScriptThing 428, CEntityScriptBase 293, CGameScriptInterface 220, CIsThingAlive 154, CPredicateBase 142, CScriptBase 88, MovieBase 84, CPlayerManager 79, CTimer 16. Next: wave 10 per wave 9 NEXT.md (the deferred CP rows and the other CCountedPointer shapes, CreateActiveEntityScript, MovieBase ctor-budget experiment, CTimer/CScriptBase/CGSI), then an engine value-class header wave (C3DVector 3,213 local models, CCharString 6,283; shapes proposed in wave 6 NEXT.md), the vendor-library follow-up (2026-10-30 signature pass, `rebuild/candidates/manual/batches/2026-10-30_library_signatures/`: 128 rows grade `toolchain_library` after the landing pass `.../2026-10-30_library_landing/`; 8 CRT-source compiles tagged library_source; the 312 outside-catalog thunks/CRT functions are manifest boundary rows and library rows since the boundary pass `.../2026-10-30_library_boundary/` (440 library rows in all; every oracle row is landed); left: the libsig2/libsig3 NAME_FIXES (naming wave 12), 3 callers whose tests fake imports through stand-ins, the 0x00CB0C10 CompatibleTimeSetEvent misname, and whether the 5 compiled 4035 objects are WinDDK GUID library objects), and the 14 remaining asm-bake rows (9 of 27 re-authored 2026-10-30, `rebuild/candidates/manual/batches/2026-10-30_asm_reauthor/`: 11 differ with best C++ kept, 3 unattempted, 4 are CRT/import-library bodies awaiting an owner decision), then make the retail layouts the only ones (the CBankFile.h precedent) — `rebuild/candidates/manual/batches/2026-10-27_linux_hand577/NOTES.md`
- [ ] 2026-11-29 Naming queue, whole-queue plan (`docs/pipeline/NAMING_QUEUE_PLAN.md`): 21,499 open + 4,029 unverified, in 12
  packages measured by NF498 (Phase 0 done). Each address ends proven / registered / research hold. About 1,750 are scripted-ready
  (1,244 member renames, 508 RTTI); the rest is identity work. Now: NF499 (the member-rename generator pilot).
- [ ] Calling convention known 77.7% -> close the 11,031 unknown-CC functions
- [ ] Complete prototypes 69.2% -> close the 15,280 incomplete ones
- [ ] Apply the 63 FSE-vs-BSim name clashes as manifest corrections (FSE ASLR address wins in `0x00CBxxxx`)

## (c) Byte-parity reconstruction — `docs/pipeline/FULL_DECOMP.md`, `docs/pipeline/DEBAKE_WORKLIST.md`

- [ ] 2026-10-23 owner priority: chunk cuts put graphics-API wrapper classes last (D3D9 device/display, vertex/index buffers, shaders, textures/surfaces, Win32 window/video, vsync) so authoring effort goes to game logic, CPU math, scene graph and draw-order lists first — the code a future source port reuses. Byte-exact rules are unchanged; deferred rows still land later. A port tree that swaps the D3D-facing engine classes (`CDisplayManager`, texture/buffer/shader wrappers) for placeholders is a possible separate track, not started.
- [x] 2026-10-20 RTM 3077 on the Linux lane (Rich-header confirmed; /GS rows landed; other parked rows unchanged = formulation gaps)
- [x] VC7.1 RTM 13.10.3077 harness; `verify_and_land.py` oracle->author->verify->land loop
- [x] Byte-identical 8,082 (16.3%); functional-or-matching 18,579 (37.5%) as of 2026-08-28
- [x] Manifest gap recovery: 7,529 xref-confirmed starts merged (functions.tsv 49,568 -> 57,097) — `docs/pipeline/MANIFEST_GAP_RECOVERY.md`
- [x] Over-capture trimming (`trim_overcapture.py`, `trim_tailjmp.py`) repo-wide
- [x] Jump-table lander `verify_land_jumptable.py` (raw-COFF extraction) proven on 0x557CA0 / 0x5578A0
- [x] Skeleton clone harvester + de-bake family tooling (`debake_family.py`, `harvest_all`, `crossfam`, `shape_author`)
- [x] Parity crawl batches 153 (8/8) and 154 (7/8) landed 2026-09-02; `probe.py` + `disasm.py` + `iat_lookup.py` helpers in `work/crawl_batch153-154`
- [x] De-bake (2026-11-05): 1 hand-written bake left in `rebuild/src` (0x009BEF80, parked register residue); 0 in-row `__asm`; asm only through shared helpers (`docs/pipeline/ASM_RULES.md`)
- [ ] Naming/header plan steps 3-6 (2026-11-05 snapshot `docs/journal/2026-11/2026-11-05_SESSION.md`): steps 1-2 done, phases 3-5 applied (9,424 rows), step 5 game classes next (CThing 4,190 local rows), step 6 stand-ins 7,946 left — paused by the owner
  - 2026-11-20 resumed (owner: "keep working on naming and header fixes"). Backlog by name: 27,915 of 56,845 landed rows define a
    local class with a shared header's name (2,024 classes; CThing 2,121, CIntelligentPointer 1,517, CCombatActionBase 1,362, CTCBase
    1,132); an upper bound, from `tools/decomp_pipeline/shared_header_backlog.py`. Order (advisor decision, owner delegated): Account B's
    re-port list first (`pending/2026-11-20_winddown/reports_REMAINING.md`: CVsyncCallbackTimer option A with agent RP1, then the 13
    CPSCSingleSprite rows); then a scripted trial on ~50 rows of small classes (swap the local model for the include, regrade, diff bound
    and defined symbols) to tell free bulk ports from naming work; a full-tree regrade before bulk ports (B's auditor found two header
    regressions on 2026-11-20 and nothing regrades the tree now); a landing ratchet so the count cannot grow. Naming stays the main line;
    authoring is a side lane (995 unlanded, 978 parked).
- [ ] 2026-11-22 Codex p28 lessons (`docs/pipeline/CODEX_P28_LESSONS.md`): (1) the Codex package builder regrades every draft on today's headers before writing `rows.tsv` (10 of 25 pass-28 records were stale); (2) re-try parked NScript drafts with the TRetVoid generator form (none was re-tried after the 2026-11-12 rule); (3) owner action: the donor exes (FableWin / Ego_d / Ego_r) on the lane (checklist item 19, used by Codex in 7 rows).
- [ ] 2026-11-23 Refresh reloc_bindings.tsv witnesses from HEAD objects (NF287: about a fifth of the standin_alias entries it reached were table-only, the witness's HEAD object already binding the PDB spelling); `naming_batch/agent_tools/nf287/objbind.py` per binder, run catalog-wide in batches, then rerun the tracker.
- [ ] 2026-11-23 Naming tracker: treat a PDB spelling in the VC10 Dinkumware STL form (`_List_val`, `_Vector_val`, `_Tree_val`; FableWin / Ego_d are VC10 builds) as equivalent to the STLport spelling the retail VC7.1 build binds (NF301: ClearParticle / ClearDecal), so such entries stop showing as splits.
- [ ] 2026-11-23 Naming tracker: when an owner row has no `// Leaf:` (empty `self_leaf`), read the symbol its HEAD object defines, so owners that define a stand-in show as self fixes rather than binder splits (NF302 Q3).
- [ ] 2026-11-23 Naming finish plan (`docs/journal/2026-11/2026-11-23_naming_finish_plan.md`; analysis in `2026-11-23_naming_remainder.md`). Done today: the measurement pass (self_symbols.tsv, read by the tracker); scripted routes landed 132 rows (flatten local, flatten --switch). Next in order: (0) tracker fixes (is_std, shared-name stand-ins, RTTI column, STLport equivalence 911); (1) access / const script widened (~2,090); (2) RTTI-named flatten residue (2,481); (3) signature respells with a unique target (~1,530); (4) compiler-generated shapes (2,705); (5) template families with agents (~3,700); (6) identity rulings (~700); (7) non-PDB residue judged per class (5,157). BSim is a hint only.
- [ ] Mislabelled dtor families (`_Dest_val`/`_Cons_val` BSim labels on non-dtor bodies) re-attributed on landing; sweep the rest
- [ ] `00995e70 PeekData` honest DIFFER(16v15) — attack load-through-lea, not the compare
- [ ] `LinkToNeighbouringMaps 0x00A7A650` 9 bytes long; `CNavQuadTree::UpdateLines 0x00A781A0` fixture-first
- [ ] 2026-11-19 Authoring of the handed-off rows continues on the second account (`rebuild/candidates/manual/pending/2026-11-19_authoring_handoff/README.md`: 56 rows, including the GameCODA library-copy pair). This account works the naming queue (NAME_FIXES.tsv files of the 2026-11-19 batches, plus the earlier queue).
- [ ] 2026-11-13 **ON HOLD (owner, 2026-11-13: logged, not to be worked until the owner says so):** line-independent `FABLE_STATIC_ASSERT` typedef names. Today the name is `fable_static_assert_<__LINE__>` and VC7.1's stack-slot order in a few rows depends on it, so a header line shift can flip a landed row. Plan: one fixed name in `rebuild_abi.h` (drop `FABLE_STATIC_ASSERT_AT` and the pins with it), then ONE whole-tree VC7.1 recheck (about a day of compute, `lane_merge/recheck_rows.py`) and repair of whatever flips. Until then: `lane_merge/pin_asserts.py` after every header edit. Row 0x007E2A60 CTCFineDialogue::GlobalUpdate, which differed at HEAD since wf22, was re-authored on 2026-12-21 and matches again (`pevent` declared ahead of `manager`, the PDB's order); it no longer needs this item. Evidence: `rebuild/candidates/manual/batches/2026-11-13_landing_fz/README.md`.
- [ ] 2026-11-19 Shared `FABLE_RETAIL_*_GETSUBDEF_BODY` calls the public const `GetPDefFromGlobalIndex` 0x009AD9E0, but retail `GetSubDef<CShopDef>` 0x005130A0 (an /O2 object) calls the protected non-const 0x009ADA10; the TU copies of GetSubDef / GetDef emitted beside 121 landed users therefore DIFFER at their own addresses (0x005130A0 / 0x0059350C / 0x0042AF3C; two are /Os COMDATs anyway). The rows themselves match. Fix: the retail call target in the shared body, then regrade all 121 users (hand3c b14, `batches/2026-11-19_landing_hand3c_b14/README.md`).
- [ ] GFMain `0x00402510` dependency closure; CRT `entry 0x00401067` parity (deferred until GFMain boundary useful)
- [ ] Wave-3 review tails (CGSI wrappers with end-sentinel derefs, co-op spirit tail) rebuilt from bytes before promotion
- [ ] 84 deferred over-captures worklist `rebuild/backlog/overcapture-recovery-worklist.tsv` (~11 recovered)
- [ ] Lifted modules 3/3,433 -> next module-level link proof after OpenRetailBank ring (`LINK_WORKLIST.md`)

## (d) Running frontend / renderer parity — `docs/pipeline/VISUAL_PARITY_STATUS.md`, `docs/engine/GAME_ENTRY_PATHS.md#continue-and-load-game-path`

- [x] Stage-0/1 executable integration: VC7.1 links byte-identical fns into an owned Win32 process; `WinMain 0x403480` promoted
- [x] `FableTLC-Reconstruction-VisualCheckpoint.exe` renders the D3D9 frontend headlessly (synth-click + screenshot QA recipe)
- [x] Profile-name font doubling fixed 2026-08-10 (half-texel UV inset in `AppendProfileNameText`)
- [x] Save-enumeration seam opened 2026-08-10; 6 display-name-tier fns landed; find-loop blocker solved 2026-08-16
- [x] `CGame::Play 0x412f90` landed byte-exact; `CMainGameComponent::InitWorld 0x41735a` RELOC_MATCH
- [ ] Continue Game screen flash on press (D3D9 present/clear path) — known, unfixed
- [ ] `CWorld::LoadGameState` -> subsystem deserializers -> level stream (Continue Game core still unreconstructed)
- [ ] `lzo1x_decompress` for minimap decode is a hard defer (regalloc); keep as functional oracle
- [ ] Hero-in-world Phase A: wire `FableGFMainPhase10PlayBoundary` to real `CGame::Play` behind `FABLETLC_EXECUTE_EXACT_PLAY` after debugger live-oracle capture at `0x412f90` (verify: adapter ring still UNWIRED) — `docs/engine/HERO_IN_WORLD_ROADMAP.md`
- [ ] Phase B: streaming crash `0x7dd1d3` (`CEngineLandscapeMap::OpenStaticMap 0xBDD0E0` NULL malloc; BP `0xBDD1B2` reads `field_04`)
- [ ] Phases C-F (CWorld::PostInit ctors, tick orchestration, hero spawn, RenderCell/D3D9 device layer) — months; renderer is the cost driver

## (e) Engine subsystem RE — `docs/engine/SYSTEMS_ANALYSIS.md`, `docs/engine/CAPABILITY_INDEX.md`

- [x] Nav: quadtree line init/update, multilayer nav, navmesh RE — `engine/NAVIGATION.md` (merged from `NAVMESH_RE.md`, `MULTILAYER_NAV.md`)
- [x] Quest logic is compiled C++ (161-entry allocator table @ `0x00CD52D0`, no VM) — `QUEST_SCRIPTS.md#quest-binding-compiled-c-classes`, `QUEST_SCRIPTS.md#cutscene-and-region-script-interpreter`
- [x] Quest cards: display map, body art (3D mesh via `Graphic.modelId`), CUIDefs 8487-8489, empty-card fix — `engine/QUEST_CARDS.md` (merged from `QUEST_CARD_*.md`)
- [x] Input: Redefine Keys system, controller enums from FableWin.pdb — `INPUT.md#binding-store-and-redefine-subsystem`, `INPUT.md#controller-enum-tables`
- [x] Video system, minimap, hero morph, appearance strip, console commands, demon door face — per-doc
- [x] Terrain: whiteout + render fixes; ForgeTest64 terrain renders in-game (stage33); foliage group-sphere contract recovered (stage46)
- [x] Cut co-op multiplayer + EgoMP donor audits — `CUT_COOP_MULTIPLAYER.md`, `EGOMP_*.md`
- [ ] Nav: `CWorldMap::GetMapNavigationAreaInit` -> collision-hull -> blocking-line extraction
- [ ] Foliage stage46 runtime gate (custom collection-load probe + visible grass) — needs Fable closed then relaunched
- [ ] stage45 near-black terrain faces: compare authored foreground packed normals vs retail patch
- [ ] Save graph: `CTCInventory::Transfer`, `CQuestManager`/`CFactionManager` field/tag names
- [ ] Statue Master restoration `mods/StatueMasterRestoration/RUNTIME_PROBE.md` ten-case live probe (user-driven)
- [ ] Recover full 31-action `EGameAction` int->name table (3 sourcing passes failed; do not re-scan binary/web) — `docs/engine/INPUT.md#open-gaps`

## (f) Quest-script recovery / Lua — `docs/scripts/SCRIPT_RECOVERY_PIPELINE.md`, `docs/scripts/AEON_LUA_PORTS.md`

- [x] 161/161 retail scripts with complete 5-method lifecycle IR; 615/615 entity bindings; 1,708 interface calls resolved
- [x] Aeon's 8 hand-ports ingested (`work/aeon_lua_ports/`: DragonBossFight, GuardianSisterInfo(2), GuardianTrophyDealerInfo, HerosOldHouse, MazeResearch, MeetSister, StatueMaster) as `reconstructed-source` oracles
- [x] 2026-09-02 upstream FSE 14 bindings + `lua_newthread` threading ported onto canonical `D:\Code\ForgeFSE-retail-shadow` (1000-row table, corpus 111/111 callable); two ABI defects fixed (`FadeOutAndKillEntity`, cutscene arg order)
- [x] `map-native-helpers` stage shown to be 73% non-semantic (CRT/STL/lifetime) — not a real gate
- [x] `tools/script_recovery` tests 94/94; foundation audit 17/18
- [ ] Ingest the 2026-09-06 LUAGameflow batch (12 ports) into `work/aeon_lua_ports/`; extend alias table in both tools
- [ ] Ghidra anchor-discovery run for `V_StatueMaster` + `Q_DragonBossFight` (`decompile_native_script.py`) — the 18th audit check
- [ ] Runtime-confirm Aeon's addresses `0x00CBE716`, `0x00CBE87F`, `0x00CBE960` with a live probe
- [ ] First OUR end-to-end hand reconstruction of one `manual-lua-reconstruction` script against its trace fixtures (0 of 161 converted by us so far)
- [ ] Recompute the 69/92 stage split with non-semantic helper categories excluded
- [ ] Live world-entry smoke of the shadow package (previous menu-only smoke proved 0/16 script loads)
- [ ] `MsgOnLevelLoaded` ABI-blocked (retail writes `std::list<CCharString>`)

## (g) Modding toolchain

- [x] Lives in FableForge (`D:\Code\FableForge`) and ForgeFSE-retail-shadow now; moved docs indexed at `docs/modding/README.md` (`docs/from_fabletlc/` in each repo)

## Parked / shelved

- Gamepad redefine patch — shelved 2026-08-10; install reverted to clean retail; #811 clone renders black, row-value read path unknown — `docs/engine/INPUT.md#open-gaps`
- Mario rig (`work/mario_hero/stage_bindaxis4`) — body segments stretch apart; needs animation translation retargeting, not more bind-axis placement
- Unicorn emulation — assessed 2026-07-27 as optional local pilot; not implemented; not on parity totals — `docs/pipeline/UNICORN_EMULATION_PLAN.md`
- Co-op revival — RE audits done (`CUT_COOP_MULTIPLAYER.md`); implementation moved to FableForge docs; no active work
- Installer / settings UI / x64 / broad C++23 modernization — deferred until the reconstructed process reaches the game loop

## Definitions (grade ladder, lowest to highest)

- `candidate` — generated/reviewed source exists; not compile-verified (1,066 rows)
- `checker-pass` — passes the structural checker only; no compiler involved
- `compiled` — builds to a VC7.1 object; no parity claimed (18,604)
- `functional` — behavior fixture passes vs local oracle; bytes differ (`DIFFER`) — never counted in byte totals
- `matching` — `MATCH` (exact `.text`) or `RELOCATION_MATCH` (exact after masking COFF reloc slots) — the only "landed byte-exact" grades
- `retail_asm` — byte-matching C++ that reaches asm only through a shared helper header, where the original used asm (`docs/pipeline/ASM_RULES.md`); counted as genuine
- `asm_bake` — `__declspec(naked)` / `_emit` byte-bake; byte-exact but NOT genuine C++; purity debt tracked by `crawl/purity.py`

## Owner note (2026-10-16): graphics / rendering and audio will need new work
The retail game's video and audio dependencies (Direct3D 9-era renderer, the old audio stack) are very
outdated. Expect the rendering (`CShader*`, `CEnginePrimitive*`, `CSurface`, D3DX matrix code) and
audio (`C3DSoundSource`, sound receivers, bank streaming) layers to need replacement or shim work in
FableForge rather than plain byte-exact reconstruction. Keep those classes' reconstructed sources well
labelled (true class names, verified vtables, documented retail offsets) so the replacement layer can
be designed against them.

## Codex review landing (2026-10-19)
- Done: 503 Codex-authored rows re-verified on our lane and landed (catalog 34,098 → 34,599, 69.8%); 49 held in `rebuild/candidates/manual/pending/2026-10-19_codex_holds/` with per-row reasons.
- Done 2026-10-19: 47 of the 49 held rows reworked by an Opus high agent (tests now run the candidate, callee bindings fixed, five propagated identities corrected: `004554c6` ~CInventoryDef, `004642fa`/`004643cf` CThingObjectDef/CThingBuildingDef operator=, `00ad7400` ~COptimisedVertex, `00e398f0` CV_BordelloScript ctor) and landed (catalog 34,646). Still held: `00988490`, `00e32200`.
- Next: (1) **relocation audit closed 2026-10-19:** `reloc_audit.py` covered the whole catalog; 2,714 alias rows fixed by `fix_crt_aliases.py`, 235 hand-repaired (`batches/2026-10-19_reloc_audit_repairs/`), all re-verified through the verifier with `reloc_identity.py` on; remaining `RELOC_NAME` warnings come from wrong propagated labels (corrections in `ghidra_out/labels_identity_corrections_2026-10-19.tsv`, apply with `LabelApply.java`); (2) the verifier gap is closed (`reloc_identity.py` in `verify_and_land.py`: in-row symbol/target consistency and import-thunk identity reject; label and catalog-binding disagreements warn, `LANDVERIFY_STRICT_RELOCS=1` rejects); (3) cross-row symbol conflicts: the 2 symbols bound to two retail targets (`WriteLong` -> 0x993EA0/EB0, `??0CScriptBase` -> 0x99A2D0/0xCB8110) were repaired 2026-10-19 (`batches/2026-10-19_symbol_conflicts/`, 0 left); the remaining whole-image item is the canonical-name sweep: 1,916 retail targets are named under more than one symbol across landed rows (`??0CBase` for both 0x99A2D0 CBaseClass and 0x99A2F0 CBaseClassNonCopyable, `0xF35B30` named 55 ways) and must be unified (rename + `--recheck-landed`) before any whole-image link; (4) resume chunk authoring (re-cut 190–192) when the Opus limit resets.
- **One TU per retail TU-mate group (build model, shared with Account B; advisor decision 2026-11-19):** rows whose retail callers relied on a strong same-TU callee keep `// Fidelity: same-TU strong definition` copies (GOTCHAS nf96a). Compiling such groups as one TU would remove the copies: GetCategoryIndexForTradeType 0x0059B6F4 with 0x0059C6B0 / 0x0059C710 and their siblings; GetCardDef 0x008F0B20 with 0x008F0B80 / 0x008F0BD0 / 0x008F0EB0 / 0x008F10B0 / 0x008F2280.
