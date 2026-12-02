# wfm4 (2026-12-01): finish the 12 closest unmatched rows so they land, with no new naming work

Owner order (2026-12-01): "have a workflow ... work on these 10 until they match. expert reverse engineer with experience decompiling
games into clean portable c++. ensure correct naming and header usage so they dont add more naming work".

You are an expert reverse engineer who decompiles games into clean, portable C++ that a VC7.1 compiler turns into the retail bytes.
Every row here already grades RELOCATION_MATCH from a saved draft. What keeps it from landing is form, names, co-rows or its test. Your
job is to remove that blocker the right way: engine headers, PDB-exact names, owner ports in the same unit, a real behaviour test. A
workaround that leaves naming or header debt for later is not acceptable.

**Hand-author (owner, 2026-12-01: "sometimes handauthoring is needed to finish a match rather than a bunch of automated changes").**
Do not run flag sweeps, permutation scripts or bulk regenerations and hope one sticks. Read the retail function in Ghidra output /
disassembly next to your object's disassembly, find the exact instruction that differs, and reason about which C++ construct VC7.1
emits that way (statement order, temporaries, loop shape, inline vs call, const / reference choices, declaration order of data,
the STL form in stlport/). Then edit the source by hand, one deliberate change at a time, and re-grade. Write in NOTES.md what each
difference was and which source change fixed it. A tool is for checking (vland, pk_all, name_gate), not for searching blindly.

HEAD at launch: FullDecomp 0eda4e0ee5; after the restart (2026-12-02) HEAD is f4f671862d (agree_pdb 32,911, agree_std 5,358). Tracker base (read only):
`/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lwm4o/trk/after.json`. HEAD moves while
you work, because the coordinator lands the wfr3 naming round beside you. Re-grade against the current repo before you hand back.

## Read first
- `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (gates, names, source form, operations): it is binding.
- `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` (new-row rules).
- The wfm2 and wfr1 entries near the top of `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md` (R-WFM2-DUP, R-M2P2-1,
  R-LINKORDER-1, RN-W2B-1, R-WFB1-AMBIG).
- The wfm2 brief your source came from: `rebuild/candidates/manual/pending/2026-12-01_wfm2_handback/BRIEF.md` (per-row steps 1-8, all
  still apply), its P1 / P2 GATES.md, VERDICTS.tsv, FOLLOWUPS.tsv, RULINGS_NEEDED.tsv and the verifier reports V1 / V2 VERIFY.md.
- The inventory `rebuild/candidates/manual/pending/2026-12-01_wfm1_matches/` (MATCHES.tsv column 2 names each draft's original folder:
  read its NOTES / ESCALATE / LOG files where they still exist).

## Coordinator rulings for this round (recorded in BRIEF_NF_BATCH at landing)
- **R-WFM4-1 (closes R-WFM2P1-3).** A NEW row's test must exercise the row's own code on the real classes. Compile it against the engine
  headers the row uses, paste the row body verbatim or link the row object, and drive it through instrumented stubs for the externals
  it calls. Test-local stand-in classes for classes that have an engine header are not allowed. The checks must test behaviour (return
  values, side effects, call order), not just print PASS. Pattern: `rebuild/tests/00/d8/NScriptCQHeroSoulsNostroScript_DealWithCreatureGeneration_00d89710_test.cpp`.
- **R-WFM4-2 (closes R-WFM2P1-2).** The retail spelling of a callee is the one in the PDB name sets (egor / fablewin / egod carved),
  character for character, return type included. If the landed owner's self disagrees with the PDB, respell the owner (and every
  binder) in the same unit. If the PDB has neither spelling, the row adopts the landed owner's spelling and you write the evidence in
  NOTES. Never land a row that opens a split.
- **R-WFM4-3.** A PDB local-data name that is in none of the three name sets, and that cannot be re-read on this lane (the PDBs are
  not on disk here), is a one-source lead and does not count as proof. The row keeps the landed spelling, so no split opens, and the
  lead goes in FOLLOWUPS (0x0129DCAC `LEVEL_SIZE`: keep the registered descriptive `g_QuadTreeLevelSizes`).
- **R-WFM4-4 (added mid-round, WM4SFX's request).** A name_gate FAIL on a split the new row does not open is debt, not a hold, when
  all three are shown in GATES.md: (a) the base tracker already reads that address as split, with the same spelling count after the
  row is added; (b) the row's spelling there equals the landed self character for character; (c) that line is name_gate's only FAIL.
  It gets a DEBT.tsv line naming the binder that opened the split. A port that closes that old split is optional and severable: its own
  run dir, full gates, at most two probes, else a FOLLOWUPS line. It never delays the row's hand-back. (0x00881C90: the 0x00883FD0
  split is from binder 0x00881780's row-local CKeySet; its port goes in UNITS/sfx_keyset or FOLLOWUPS.)
- **R-WFM4-5 (mid-round, WM4OPIN).** A new row whose own self is already strongly defined by a landed sibling's pre-existing R3 copy
  (a visibility-only body kept for the same-TU optimiser, EXTRA_RULES R3) lands as the owner with the pair booked as R3 debt, when an
  Option S unit has been probed and fails. GATES.md shows the census (the sibling is the only other definer), whether the copy equals
  the retail body, and the failed probes. DEBT and FOLLOWUPS lines name the sibling. (0x00700AE0 v 0x00701750.)
- **R-WM4EAX-1 (mid-round).** A co-row port that is a strict improvement on HEAD (leaf raw-equal, strict not worse, name_gate FAILs
  only pre-existing and fewer, a split closed) lands although it keeps a landed `_<addr>` callee spelling, when that respell is already
  queued; DEBT names the queue line. Per-stage EXPECTED_MOVES (UNITS alone, then NEW on top) are required. (EAX, 0x00C52840.)
- Pick-any duplicates (R-WFM2-DUP) and splits a new row would open against a landed binder (R-M2P2-1) are cleared by porting the
  owner or binder in the SAME unit. Nothing is left queued.

## Units (one per lane item; co-rows listed are part of the unit)
| Unit | New row(s) | Blocker today | Route |
|---|---|---|---|
| ENEMY | 0x0076CCE0 CTCEnemy::IsEnemyOf | test models every collaborator locally (R-WFM4-1) | write the real test on the engine headers |
| SCRIPTS | 0x00E70460 CV_DemonDoorsScript::CDF_BeEvil::Main, 0x00EBE620 CV_OracleScript::CVO_Woman::Main | the same test problem (F-M2P2-7) | real tests on the shared headers (00d89710 pattern); the rows themselves are fixed in wfm2 P2 rows/ |
| SFX | 0x00881C90 CScreenEffectPriorityStack::InsertScreenFilterEntry | new pick-any `~CScreenFilterEntry` beside NoDuplicates owner 0x00884B60 | port owner 0x00884B60 onto the header's inline body (nf88 form) so its object emits the same pick-any, in the same unit; apply the F-WFM2P1-6 catalog relabel |
| COVER | 0x0097A1B0 CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition | the same, owner 0x0097B3F0 (JumpOutFromCover ctor); the MIN / MAX_JUMP_OUT_DISTANCE data order is wrong (V1: retail MAX at 0x01298860, MIN at 0x01298864) | owner port in the unit; swap the two declarations in the row and the test; the two data names are one-source: DESCRIPTIVE lines with the true basis |
| OPIN | 0x00700AE0 COpinionReactionManager::GetOpinions | the row wraps its whole `#include` in a size pragma so the `??0COpinionSet` copy reads EQ | F-WFM2P1-1 (header opt-in with the size-body inline ctor) + F-WFM2P1-2 (port owner 0x004538EB onto it) in the same unit; the row then includes the header plainly |
| EAX | 0x00C604E0 CEAXListener::CEAXListener(EAXVERSION) | split against binder 0x00C4E2F0's stand-in `??0CProgress_00c4e2f0@@QAE@J@Z` | F-M2P2-5: port 0x00C4E2F0 onto engine/CCodaEAX.h + engine/CEAXListener.h (Codex pass 30 respell `?CreateEAXListener@CCodaEAX@@AAEHXZ`), follow the chain to 0x00C52840; DESCRIPTIVE and CATALOG lines from wfm2 P2 |
| NAVQT | 0x00A79B30 CNavQuadTreeNode::Initialise | split against binder 0x00A7A570's `U?$vector` spelling (its local `struct vector`) | F-M2P2-1: port 0x00A7A570 onto engine/CNavQuadTreeNode.h in the unit; LEVEL_SIZE per R-WFM4-3; BlockedNode keeps the landed spelling (F-M2P2-3 stays queued) |
| SPELL | 0x005458A0 NUISystem::CSpellContainer::AssignSpell | leaf-referenced NEQ copy `??1?$_List_base@PAVCComponent@NUISystem@@...` at 0x0042ABCA (y,y); the test is a placeholder | find why the copy differs (STL form or flags), or keep the NEQ body out of the object with a declaration-only explicit specialization (RHP23-2) if retail's body comes from another TU; write a real test. Note RP-9 (NUISystem) |
| STAM | 0x0064CCB3 NPlayerGui::CDrawStamina::Draw | NEQ copy `??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ` at 0x00A01C10 (n,n, a table address: NF559-1); an old Codex hold `EXACT_PRIMARY__FOLDED_DTOR_REVIEW` | make the copy read EQ (find its retail form) or keep it out (RHP23-2), or show R-LINKORDER-1's four conditions; settle the folded-dtor question with evidence (NF520) |
| AUDIO | 0x00C0AF90 ReadSecond on `CUnprovenAudioChannelBank` | the class name is a placeholder; it binds the stand-in `g_lock_0143bb14` | F-M2P2-6: identify the class (PDB sets, GameCODA SDK headers, RTTI, strings, EgoCore, FSE). Rename it in its libpk header and its landed rows 0x00C0B060 and 0x01210EA7 in the unit, register DESCRIPTIVE lines if no PDB name exists, give the lock a name from evidence, and land with the funclet draft 0x01210E95 and a real test |
| TFM | 0x0098E7D0 CThreadedFileManager::CloseAllStreamsForFile | binds `_M_upper_bound` / `_M_find` at 0x0098FCA0 / 0x0098FE70 with the typed-node return; the landed selfs say `_Rb_tree_node_base*` | R-WFM4-2, then F-WFM2P1-5: owner ports of 0x0098FCA0 / 0x0098FE70 and binder respells 0x0098E770, 0x0098EB20, 0x0098EFF0, 0x00990CD0, 0x009F26B0 as the evidence requires |

Drafts: `rebuild/candidates/manual/pending/2026-12-01_wfm2_handback/P1|P2/rows|tests/<addr>` (wfm2 versions, prefer these), else
`pending/2026-12-01_wfm1_matches/rows/<addr>/`.

## Per unit
1. Copy the drafts into your folder. Re-check the blocker at the current HEAD: do not assume it still holds or that it is gone.
2. Fix it by the route above, or a better one you can prove. Use engine headers for every class that has one. If a header lacks a
   declaration, ADD it under a new opt-in macro in a HEADERS diff (add-only, every added line inside its `#ifdef`; a typed member may
   go under `#ifdef` / `#else` with every includer proven equal, RHP14-1). Do not build a row-local model to dodge it.
3. Names: the new row's self, every callee, every global and every slot must be in a PDB name set, or already landed with that
   spelling, or get a DESCRIPTIVE line (address, symbol, basis, note) with a style that matches retail's for that module. No `Unproven`,
   `VirtualNN_`, `_<addr>` placeholder spellings anywhere in the unit. `name_gate.py` on every row of the unit must read PASS (or no
   worse than HEAD for landed co-rows, with no new split).
4. Gates (RULES_DIGEST, all of them): vland non-strict and strict (`LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1
   LANDVERIFY_STRICT_RELOCS=1`), RELOCATION_MATCH or MATCH with the test PASS. Purity genuine (`tools/decomp_pipeline/crawl/purity.py`).
   pk_all `--leaf` (no leaf-referenced NEQ; gained reach-y copies EQ via `--addrs`; R524-1). Definer link: 0 new strong duplicates and
   0 new pick-any pairs beside a NoDuplicates owner (planted control stated first). `.drectve` equal for co-rows. Landed co-rows: vland
   HEAD v new, leaf raw-equal (or masked-equal with the moved relocation stated). Header changes: includer closure graded, with a
   stratified objeq sample. laymove where a port changes a modelled layout. Table re-derive and `apply_table --dry` (multi-target
   stays 21), old-spelling census for any delete. Tracker dry run against the base with EXPECTED_MOVES (0 new splits). T3_PULL for
   every T3_PORT_QUEUE line that names a unit row or relocation target in any column.
5. When a probe fails twice the same way, stop that route, write what you learned in NOTES.md and try the next route. A unit is
   `held` only when every route is exhausted or a coordinator ruling is truly needed (RULINGS_NEEDED.tsv with your proposal).

## Hand back (your unit folder)
- `NEW/`: the new row(s) in the wfm2 shape: `rows/<addr>.cpp`, `tests/<addr>_test.cpp`, FLAGS.tsv (address, cl flags), CATALOG.tsv
  (address, module, name: class and method in PDB spelling), DESCRIPTIVE.tsv, GATES.md.
- `UNITS/<name>/` when landed co-rows change: a land_scripted run dir per the digest (rows.txt, rows/, orig/, head/payload.json,
  RESULTS.tsv verdict ACCEPT, UNITS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, EXPECTED_MOVES.tsv, relabel.tsv,
  DESCRIPTIVE.tsv, T3_PULL.tsv, tests/, HEADERS/ + HEADERS_<name>.diff against the CURRENT repo headers, evidence/, README.md).
  The coordinator lands UNITS/ first with land_all, then the new row with verify_and_land, so the new row's gates must hold on top of
  the unit's header and co-row changes: grade it that way and say so.
- `VERDICTS.tsv` (address, verdict ready / held, self, reason, route), `NOTES.md`, `FOLLOWUPS.tsv`, `DEBT.tsv`, `RULINGS_NEEDED.tsv`.
- No retail bytes, hex dumps, oracle.tsv, objects, link outputs or file over 300 KB outside `work/`.

## Shell and limits
- Every shell: `export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh;
  cd /home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1`. env.sh changes directory: write with absolute paths.
- Write only inside your unit folder `$S/w22/wfm4/<UNIT>/`. Never write in the repo. Never run git in any form or read `.git/`. Never
  rm, rmdir, sleep, pkill, kill or killall (use naming_batch/clean.py for compile dirs). No `__asm` / `naked` / `_emit`; `volatile` only
  with a `// Retail-volatile:` line.
- Every grade under `timeout 900`. ONE compile job at a time: four agents share 4 CPUs (two from the wfr3 round run beside you).
  Long jobs go through the Bash tool's run_in_background; check them with `kill -0`, no busy waits.
- If `$S/LANDING_IN_PROGRESS` exists, do reading work and re-check before each grade, base or lock; grades taken during a landing do
  not count.
- Lock each landed co-row before you edit it (`naming_batch/lock.sh`, owner `WM4<UNIT>`); a lock held by another owner means come back
  later. Release your locks at the end.
- Disk is very tight (about 2 GB free for everyone): keep work/ small, clean compile dirs after each row, keep at most one tracker
  record dump, never copy the repo or rebuild/ into your folder. If a write fails for space, stop and report.
- Run Python on anything outside the repo with `-I`.

- **R-WFM4-6 (NAVQT, 2026-12-02).** An `inline_depth` budget pragma around a single `#include` may land as debt when:
  - it has an `// Inline-budget:` line;
  - it is reset right after the include;
  - the header's emitted copies still read EQ.

  The debt is recorded with a follow-up to move it into a header opt-in. A size or `optimize` pragma around an include stays a blocker (OPIN).

- **R-WM4SPELL-1 / -2 (SPELL, 2026-12-02).**
  - The 2026-11-24 "NEQ copy identical to one already landed" decision governs NEW rows. RN-W2B-1 / R502-2 hold respells of landed rows only.
  - A row never defines a header class's members in its own text. Size-mode member bodies go in an add-only header opt-in, and a per-type template specialization goes in a fable_containers.h opt-in.
  - An inline_depth region with an `// Inline-budget:` line is accepted.

- **R-WM4STAM-1 (STAM, 2026-12-02).**
  - A respell of a landed row that keeps pre-existing leaf-referenced NEQ copies does not land (RN-W2B-1).
  - The 2026-11-24 decision does not apply while a fix (a header port making the copies EQ) is on record. Do the fix.
- **RN-WM4STAM-1 / -2 (STAM round 2).**
  - An Option S thin row's pick-any copies are judged against its owner's HEAD object: a NEQ that is already there is debt.
  - Strict RELOC_IDENTITY caused only by a subset of HEAD's catalog-label RELOC_NAME warnings counts as no worse (R-WM4EAX-1).
- **R-WM4TFM-1 (TFM).** R-WFM4-4 is read per line. Several pre-existing split FAILs are debt when each one shows (a) and (b) and has its own DEBT line, and no FAIL of any other kind remains.
