# NF553 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF553. Lock owner NF553. Pool: POOL.tsv (107 rows).
Tools: NF552's tools/, hptools/, hp18tools/, input/, tracker scripts copied (agentNF552 -> agentNF553, W501_OWNER NF553; job_bat / job_ng /
callee544 retargeted base1 -> base2). New: tools/shape553.py (item-2 shape scan, no bytes printed), scr553.py (pool spellings per address),
base553.sh, job_ng553.sh, chain553a.sh, gs418.sh (flagged grade of 0x00418C3B), job_trk553.sh / job_trk553b.sh.

## HEAD
- base1 (885b43795d's predecessor tree, agree_pdb 32,455) was taken at 20:16, before NF551's landing marker appeared (20:20); I took no lock or
  orig/ copy then (the lock loop stopped at the marker before its first lock). base1 is not used for any gate.
- After "HEAD moved" (885b43795d, agree_pdb 32,473): marker absent; locks + orig/ copies (8 rows), then base2 (REPO_STABLE, 32,473 = the
  coordinator's figure; head ref equal before and after). None of NF551's 18 rows or its deleted table line touches my rows (r29/nf551_spellings.tsv).
- During the tracker job FullDecomp moved 885b43795d -> ce111de785 with no marker visible to me. `find rebuild/include rebuild/src rebuild/tests
  rebuild/oracles rebuild/build_candidates.ps1 rebuild/candidates/manual/naming rebuild/manifest tools/decomp_pipeline -newer work/base2.done` lists only rebuild/manifest/landed_metrics.json (generated metrics, not a gate input; rechecked at hand-back), and
  every tracker run carries base2's REPO_STABLE stamp. orig/ re-checked at hand-back: 8 / 8 sources and tests equal (evidence/origcheck_final.txt).

## Run dirs (8 rows, all full gates)
| run | item | rows | units | tracker v base2 (EXPECT first: tracker/EXPECT_NF553.txt) | table |
|---|---|---|---|---|---|
| B1 | 2 (F552-6) | 0084cf60 | own | +1 (CHANGED agree_unverified -> agree_pdb) | none |
| B2 | 3 (F552-7) | 0064e019 0049319c | 00434840 | 0 (selves unchanged; Start never tabled; 0x00434840 stays split on 0x0066EA46's _Methods line, F553-1) | none |
| B3 | 1 | 00584edc 00647457 00418c3b 00af4530 00a77e80 | own | +7 SPLIT_CLOSED (5 rows + 0x00AF28C0 / 0x00AEAB00) | 2 replaces (00af4530 witness) |
t_ALL: agree_pdb 32,473 -> 32,481 (+8), split_fixable 3,846 -> 3,839, 0 NEW_SPLIT (tracker/out/trkdiff_ALL.*). Catalog line (0x0084CF60) applied first.

## Gates
- vland strict HEAD -> new: 0084cf60 HEADER_POLICY -> MATCH PASS (HEAD's warn gone; new STANDIN_LEAF answered by the catalog relabel, D553-3);
  B2 / B3 HEADER_POLICY both sides with identical warning sets (evidence/vland/warncmp.txt). Non-strict: MATCH / RELOCATION_MATCH PASS HEAD and new.
- Leaf raw-equal 8 / 8 (objcmp); .drectve EQUAL 8 / 8. objcmp DEF/UND deltas = the intended selves / callee spellings only, plus 0x00A77E80's
  pick-any const operator[] (NOADDR, leafref n / reach n, R524-1).
- pk_all --leaf --addrs: no new NEQ. 0x00AF4530's DeleteData NEQ (reach y) is HEAD's too (pk_h = pk_n; D553-1).
- Definer link (EXPECT written before each control): unit added 0 in B1 / B2 / B3; control +1 each (one strong symbol in the planted copy).
- Callee pairs: differential = exactly the respelled pairs (B2 Start -> Open x2; B3 CPSCFactory -> GetPSCManager / AllocatePSC); absolute: every
  new pair TABLE or SELF (0x00418C3B re-graded with /GS, F553-6).
- Table re-derive: every witnessed line REPRODUCES except B3's two stand-in lines, replaced in TABLE_CHANGES (the PDB pairs were tabled nowhere).
- Census: compiled (work/cen_b1 / b2 / b3, 27 objects, 0 FAILED; filtered nm in evidence/census) + text census of rebuild/src and rebuild/tests:
  no other landed object emits an old spelling (0x00447A40 defines a different, 4-argument OnEngineSurveyLMBHeld spelling); the new
  spellings' other objects are UND users (the table witnesses) or the callees' own selves (0x00AEAB00 / 0x00AF28C0).
- Layout: B1 laymove548 SAME_OFFSET (f98 152 = LeftStickVector 152; header sizeof 0xA4 asserted); B2 / B3 layout541 SAME_FIELDS 7 / 7.
- name_gate: 0084cf60 FAIL(2) -> PASS; every other row fewer failures (00418c3b with --flags /GS 12 -> 11).
- Vftables: no new object emits a ??_7 (slots_obj: CENSUS_OBJ only).
- Names: every new spelling is in Ego_r.pdb and FableWin.pdb; no descriptive line. Item 2 name by NF539-1 (evidence/shape553.txt,
  cbase_pdb_names.txt): within NCameraModes::CBase the only PDB name of signature void(const C2DVector&) without an address is
  SetLeftStickLookAround; the body shape (two-word copy to this+disp, ret 4) occurs inside the CBase TU span only at 0x0084CF40 (+0x90, SetRightStickLookAround)
  and 0x0084CF60 (+0x98); every other unproven address in that span has another arity / type (manifest). The same-shape bodies elsewhere
  are named setters of other classes (NUISystem, agree_pdb) or unproven bodies whose this-offsets (+0xB0, +0x100, +0x110, +0x190, +0xD18) lie
  past CBase's asserted sizeof 0xA4, so they cannot be CBase members. Retail offsets +0x90 / +0x98 (the PDB's +180 / +188 are another build's).
- Hash-keyed lists: no datum_witnesses / einit / fold / descriptive line is keyed to a row (00af4530 appears only inside another row's note).
- Includers: none of the 8 sources is #included anywhere.
- T3: nf287 line 94 (0x00434840) and nf300 line 529 (binder 0x00418C3B) pull and restore; nf303 lines 749 / 931 (0x00AF28C0 / 0x00AEAB00) close.
- Tests: only 0x0084CF60's HEAD test declared the old free function, so B1/tests/0084cf60_test.cpp is the edited test (header + raw CBase
  image; PASS under vland); all other HEAD tests are self-contained and kept.

## Departures / process
- One stray command `python3 -I -B $A/tools/clean.py` (a path that does not exist in tools/; stderr suppressed) ran and did nothing.
- 0x00418C3B's first grade_src (job_bat) ran without /GS and DIFFERed (HEAD and new alike); re-graded with gsrcflags550 and the flagless
  HEAD JSON moved to work/stale_grades (mv, not rm). t_B3 / t_ALL were rerun after the spec failure this caused; their stale logs were removed with clean.py.
- The gs418.sh grade and the two /GS name_gate runs of the first B3 pass ran in the foreground (each under timeout 900, no other job running).
- B3 was regraded after two source edits made on review: 0x00647457's new include moved above its `#pragma optimize` lines (F519-3),
  and 0x00A77E80's row-local node slot 15 declared const as engine/CANavQuadTreeNode.h line 151 does (a virtual call: no symbol). The first
  B3 pass's work dir, evidence and grades were cleared with clean.py; every B3 figure here is from the second pass (tools/chain553b.sh).
- Claims: COORDINATION_CLAIMS names 0x00434840 only in NF372's slice, status done. HEADER_QUEUE / HOLDS / NF541..NF552 FOLLOWUPS: only
  NF552's F552-6 / F552-7 lines (this brief's items) name my addresses. No header declares an old signature of a B3 self (the five headers
  declare the new ones: CTCInventory.h 127, NPlayerGui_CMultiStatBar.h 15, CMainGameComponent.h 302, CParticleSystem.h 141, CNavQuadTree.h 105).
- No git, no rm / rmdir, no sleep, never /dev/null as a file argument of mv, cp or sed -i, no write outside my folder; every grade under timeout 900; one compile job at a time.
- While the B3 regrade's tracker stage ran I cleared work/trk/base1 (unused) and, by mistake, work/rwork_head (the root_head sandbox's
  `work` scratch, not read after the B3 vland grades had finished); I recreated it empty at once. No gate read it afterwards.
- At hand-back: marker absent, FullDecomp ce111de785, orig/ 8 / 8 equal, locks released (LOCKS.txt), work/ cleared with clean.py
  (the small screen / verdict / head-ref files kept in evidence/).
- B3 second pass = first pass on every gate: leaf raw-equal 5 / 5, .drectve EQUAL, pk unchanged (D553-1 only), link unit 0 / control +1,
  strict warning sets identical, non-strict PASS, name_gate fewer, layout SAME_FIELDS, re-derive as TABLE_CHANGES, t_B3 +7, t_ALL +8.
