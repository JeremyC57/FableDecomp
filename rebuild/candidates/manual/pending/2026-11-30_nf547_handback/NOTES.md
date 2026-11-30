# NF547 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF547. Lock owner NF547.
Tools: NF545's tools/, hptools/, hp18tools/, tracker/ copied (agentNF545 -> agentNF547, W501_OWNER NF547); hptools/mkinc.py patched so it
never unlinks (overlay mirror disabled: no header overlay is used). New: tools/screen547.py (screen545b + NF544..NF546 hand-backs, this
brief's not-yours list, klass >= CF), tools/draft547.py + rundraft.py (exact-once drafts from the tree / orig copies), tools/chainP1.sh,
chainG.sh, chainH.sh, job_linkU1.sh, cg547.sh (calleegate502 over the STRICT=0 vland objects), rederive547.py, mkspec547.py (CATALOG.tsv in
D1 form), mkspecall547.sh.

## HEAD
- Read and screen only until "HEAD moved" (16462820bf, NF545 + NF546 landed, agree_pdb 32,408). Marker checked absent before the base and
  before every lock / orig round. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,408 = the coordinator's figure.
- The 46 changed spellings (r29/nf545_546_spellings.tsv): none of my rows names an old spelling or its method on that class.
- Every orig/ copy was taken after the message (work/orig_all; cmp-equal to the tree when the run dirs were built).

## Screen (screen/)
- pre_item1.tsv / pre_item3.tsv (PRE-MOVE: run on the tree before "HEAD moved"; every row I took was re-checked on the current tree against
  HOLDS / HEADER_QUEUE / T3 / locks at hand-back): screen547.py (item 1 score-2 rows; item 3 the other-definer rows), klass >= CF, excluding NF539..NF546
  hand-backs (batches and held_rows), HOLDS, HEADER_QUEUE, T3 columns 2-3, live locks and this brief's not-yours list.
- Item 2 rival check on base1 (evidence/item2_rival_check.txt): tracker entries 0x009B9530..0x009BA900 with no CStringParser name are the
  CParsedItem accessors (named, other shapes) and the CParsedItem stand-in 0x009B9930 (void (long)); no catalog address in the range lacks a
  rec entry. No rival of the bool (const CCharString&, CParsedItem&) shape.

## Probes (work/probe_*.txt, probe run dirs moved to work/probe_dirs/ so batches/ holds only the four run dirs; summarised in evidence/probes.txt)
- P1 / P2 / P3 / P6 / P7 / P8: the drafts, HEAD v new objects and objcmp (leaf = the draft's `// Leaf:`).
- PD: OnCreate 0x00744ED0 with SetSightRadius / SetExtendedSightRadius declaration-only (NF538-1 demote): leaf 157 -> 138 B (raw unequal).
- PN: the same two bodies `__declspec(noinline) inline` (NF540-3 as written): 157 -> 138 B. Plain `inline` (P1): 157 B raw-equal, both
  copies strong -> pick-any. U1 takes plain `inline` (RULINGS_NEEDED NF547-2).
- U1 v1 (strong rows + pick-any owner copies) failed the definer link (added 2: a strong row self v OnCreate's COMDAT copy is an LNK
  duplicate; batches/U1/evidence/link/v1_strong_rows_unit.txt). U1 v2: the rows define their self `inline` and emit the pick-any copy through
  an anonymous-namespace helper (the landed 0x007AA840 FinishMove form, NF535-1 / NF540-3 row-carried form): both copies COMDAT.
- P4 / P5 (CHandleBasedMemoryPool unit with PartialDefragment 0x00A02DF0): the three rows port raw-equal (47 / 209 / 285 B), but
  PartialDefragment's 585-B leaf goes raw-unequal under both the plain-inline and noinline-inline forms (`mov ecx,ebp` before the
  TestIfAreaIsGrowable call): not handed back (F547-3, RULINGS_NEEDED NF547-1). Locks released.
- P6 (0x007305F0): CDoorDef's retail branch has no +0x38 member (F547-4). Lock released.

## Run dirs (15 rows, +14 agree_pdb expected and measured: firm +12 (A1 9, A2 2, I2 1), contingent +2 (U1, RULINGS_NEEDED NF547-2); all full gates)
| run | item | rows | units |
|---|---|---|---|
| A1 | 1 (lead 0x006AFE20) + 3 (self-only closers) | 0x00A01F80 0x006AFE20 0x00A0AA30 0x00A0AC60 0x00A0AE40 0x00A0AE70 0x008389A0 0x00A0B480 0x006CEEA0 | own |
| A2 | 4 (other-definer rows whose named definer defines another overload: self-only) | 0x00A0ABE0 0x00A0ACA0 | own |
| U1 | 1 (lead, with its definer) | 0x00744500 0x00744540 0x00744ED0 | 00744ed0 |
| I2 | 2 (NF545-1) | 0x009BA170 (+ catalog relabel) | own |
Held: held_rows/H1 (0x009FC4F0: callee gate, HOLD.txt). Not handed back: the CHandleBasedMemoryPool unit (F547-3), 0x007305F0 (F547-4).

## Gates
- vland strict HEAD v new: HEAD HEADER_POLICY on 0x00A0AA30 / AC60 / AE40 / AE70 / B480 / 0x006CEEA0 / 0x00A0ABE0 / ACA0 and 0x009BA170;
  new MATCH / RELOCATION_MATCH on all but 0x009BA170, which stays HEADER_POLICY (its row-local model is kept, as HEAD's: same two WARNs).
  STRICT=0: MATCH / RELOCATION_MATCH, behaviour PASS 15/15. Strict WARN sets (warncmp537): SAME 7, FEWER 8, MORE 0.
- Leaf raw-equal 15/15 (objcmp). .drectve EQUAL 15/15.
- pk_all --leaf --addrs: `# leaf` names the new self 15/15. No NEQ copy anywhere. Gained copies: CDefPointer accessors (Get, operator->,
  IsNull), CWorld::GetFramesPerSecond / CMainGameComponent::GetConstantFPS inlines, CRenderManagerCore::AttachD3DTextureToStage: NOADDR
  leaf n reach n. A2's gained pick-any ?AttachTextureToStage@CRenderManagerCore@@QAEXJPBVCTexture@@@Z reads EQ at 0x009A0CF0 (79 B; leaf n
  reach n). U1: OnCreate's SetSightRadius / SetExtendedSightRadius pick-any copies read EQ at 0x00744540 / 0x00744500; the rows' own
  pick-any selves are their leaves.
- name_gate: PASS on 11 rows (HEAD FAIL 2..6), 0x00744ED0 PASS both; 0x00744500 / 0x00744540 2 -> 1 (the TU-local emit helper's LOCAL_CLASS, like for like as
  NF543-3); 0x009BA170 4 -> 3 (HEAD's own SHARED_HEADER_AVAILABLE / LOCAL_CLASS of the kept row-local model; F547-1).
- Layout (layout523, clang): DIFF on the 13 class moves by design (flat or renaming-include view v the retail branch), SAME on 0x00744ED0
  and 0x009BA170; sizeof equal on every row (CHandleBasedMemoryPool 1124, CTCPhysicsBase 64, CRenderManagerCore 15648, CThingGameObject
  208, CTCWife 236, CTCPerceiveThing 88, CStringParser 36). Every touched member is read at the same displacement (leaf raw-equal); e.g.
  0x008389A0's bool:1 pair sits at +200 bits 0-1 where HEAD's opaque byte array sat at +200.
- calleegate502 (STRICT=0 objects): callee PASS 15 (A1 re-run on its 9 rows), definers (??_7 / ??_G / ??_E sets) PASS 15, planted control FLAGS 15. No row emits a
  vftable (slot reader: 0 slot rows).
- Definer link (EXPECT first: tracker/EXPECT_LINK.txt): A1 added by set 1: 0, control +1 (?UpdateLargestFreeArea@...@AAEXXZ); I2 0,
  control +1; U1 v2 0, control (HEAD's OnCreate object planted) +5 exactly as stated; A2 added by symbol 0 (line count 62 -> 64: the two
  pick-any AttachTextureToStage copies against the strong 0x009A0CF0, a symbol HEAD's link already duplicates: 41 landed objects besides the strong 0x009A0CF0 define the pick-any copy,
  evidence/old_spelling_census.txt), control +1. A2 lands under NF545-2 / RHP29-1 (added-by-symbol 0); U1 v1 (strong rows) measured +2 and
  was redone.
- Old-spelling census (compiled HEAD sources naming the methods: A1 65, A2 57, U1 46, I2 40 objects, rc 0 all): every old self is
  emitted only by its own row. 0x009BA170's old ?ReadAsStringUntilString@CStringParser@@QAE_NPAVCCharString@@PAVCParsedItem@@@Z: only
  itself (F543-5's HEAD duplicate with 0x009BA110's old spelling is gone since NF543). 0x006B0780 emits its own row-local
  ?CalculateRadius@CTCPhysicsBase@@QAEMXZ (QAE, not the self IBE): the named definer defines no copy of 0x006AFE20's self. No old self has
  a table line; no table line needs a change.
- Table re-derive (rederive547.py on the new grade JSONs): the one line a row witnesses (U1: ??$GetSubDef@VCPerceivedThingDef@@...
  -> 0x00746100, witness 0x00744ED0) reproduces; no new pair in any run dir. TABLE_CHANGES / HAND_TABLE_CHANGES empty.
- Tracker (EXPECT first: tracker/EXPECT_NF547.txt): base2 (same tree, FullDecomp 8288a40b48) v u_ALL: SPLIT_CLOSED 13, CHANGED 1
  (0x009BA170 agree_unverified -> agree_pdb), agree_pdb 32,408 -> 32,422 (+14), 0 NEW_SPLIT, REPO_STABLE. As expected.
- Names: every new self is in Ego_r.pdb and FableWin.pdb (evidence/pdbsets.txt). No descriptive line.
- T3: no T3_PORT_QUEUE line names any row (any column); T3_PULL.tsv empty. HOLDS line 170 (0x009BA170) is answered by I2.
- Per-run tracker compares (base2 v u_<run>): A1 SPLIT_CLOSED 9, A2 SPLIT_CLOSED 2, U1 SPLIT_CLOSED 2, I2 CHANGED 1; REPO_STABLE each
  (tracker/trkdiff_*.txt).
- Tests: HEAD tests are self-contained (no row-source include) and are unchanged; behaviour PASS on the new objects. The one edited
  test (0x009FC4F0) went with the held row.

## Stop rule
- 15 rows ported and gated (14 address moves + the unit owner 0x00744ED0, self unchanged), so the owner's floor (15) is met, by one row.
  The remaining item-1 / item-3 rows are mostly header-lane work (F547-1 .. F547-8) or carry heavy row-local D3D / container / camera
  models (FAMILY_YIELD.tsv); the cheapest next units: 0x009FC210 + 0x009FC4F0 after F547-8, 0x00744470 / 0x007444A0 in U1's form (F547-2),
  0x00A0B0A0 / 0x00A0B140 after F547-5.

## Process notes / departures
- tools/job_setup543.sh (the base) and tools/job_trk547.sh (the tracker runs) were started with a shell `&` instead of run_in_background;
  each ran alone (no compile overlapped either) and was checked by its done / stable files. Recorded as a departure (as NF545's chainN1).
- One `rmdir` of an empty directory in my own folder (batches/A1/tests, after its only file moved to held_rows/H1): a removal command that
  is not clean.py. Recorded as a departure.
- U1 was gated twice: v1 (strong rows) failed the definer link (+2), its evidence is kept as batches/U1/evidence/link/v1_strong_rows_unit.txt
  and work/U1v1_evidence; v2 is the handed-back form.
- FullDecomp moved 16462820bf -> 8288a40b48 between base1 and the tracker runs without a landing marker visible to me. `find rebuild/include
  rebuild/src rebuild/tests rebuild/candidates/manual rebuild/oracles -newer work/base1.done` finds no file, and every orig/ copy is cmp-equal to
  the tree, so the objects and grades are on the same tree; the tracker compare uses base2 (agree_pdb 32,408), taken on 8288a40b48 with the u_* runs.
- 0x009BA170 stays HEADER_POLICY under STRICT vland (RELOCATION_MATCH at STRICT=0), as the landed 0x009BA110 (same row-local form).
- A1 was first gated with 10 rows; after 0x009FC4F0 moved to held_rows/H1 the callee gate and the definer link were re-run on the 9 rows
  (callee PASS 9; link added 0, control +1 as stated), and the 10-row evidence lines of 0x009FC4F0 moved to held_rows/H1/evidence.
- Folder kept small at hand-back: the base1 and per-run tracker sandboxes were cleared with clean.py (their diffs are tracker/trkdiff_*.txt); base2 and u_ALL are kept in work/trk.
