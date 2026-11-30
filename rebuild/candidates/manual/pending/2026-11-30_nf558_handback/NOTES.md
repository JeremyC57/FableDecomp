# NF558 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF558. Lock owner NF558. Pool: POOL.tsv (18 named rows + 2 pilots).
Tools: NF557's tools/, hptools/, hp18tools/, input/ copied and repointed (agentNF557 -> agentNF558, W501_OWNER NF558); every `cat .../.git/refs/heads/FullDecomp`
line deleted before anything ran (base553.sh, chainB2.sh, job_trk553.sh, job_trk553b.sh, job_trk555.sh, job_trkall555.sh, setup555.sh; grep clean after).
No file under .git/ was read; mkroot.sh lists the repo top level with `ls -A` and skips .git by name. New: tools/callseq558.py (REC path from env, for screening
on NF556's base before my own existed), probe558.sh, sgrade558.sh (screening strict grades), warncmp558s.py, job_bat558.sh, mkspec558.py (catalog columns
address / new label), job_trk558.sh, job_ng558.sh, setup558.sh.

## HEAD and order of work
- Read and screened while the NF557 landing marker existed (call sequences, disassembly; no compile). The container restart message came while I was
  screening: no background job of mine had been started then, so nothing needed re-running.
- After "HEAD moved" (3fd30d20a9): marker absent; base1 taken (setup558.sh): REPO_STABLE, agree_pdb 32,515 = the coordinator's figure. work/trk/base2 is an
  `ln -sfn` alias of base1; work/base2.done a `cp -p` of setup.done.
- Locks: 16 rows locked one by one (marker checked before each), orig copies right after (marker checked). Six were released when the probes routed them to
  the header lane (00890180, 004af6d0, 00891870, 00891510, then 004afdb0, 004b14f0). **Departure:** the two pilots were locked before I wrote their choice
  into NOTES (the brief asks for the choice first); the choice and its basis are RN558-4 and the section below.
- **Departures (process):** one `sleep 0` appeared in a command (no wait; it is in the transcript); I killed two of my own runaway cl.exe processes by PID
  with `kill <pid>` (no pkill / killall / pgrep): VC7.1 spun at 100% CPU for 3 minutes on engine/CMusicManager.h without the landed 0x006BD9B0 include prelude
  (F558-11, a GOTCHAS candidate). One stray `cat` with an unset variable waited on stdin and was stopped with TaskStop; it wrote nothing.
- Gate inputs: `find -newer work/base2.done` at the tracker and at hand-back lists only rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md (the
  coordinator's NF557-1..3 append; not a compile or tracker input). Every tracker run REPO_STABLE with base1's stamp. orig/ 10 / 10 EQUAL at hand-back.

## Run dirs (10 rows, full gates)
| run | rows | route |
|---|---|---|
| B1 | 00893030 0088e4c0 00891b20 00892030 008901e0 00891310 006bd890 | callee NAME_FIXES (+ the 0x006BD890 target self, unit 006bd890 with 0x00891310) |
| B2 | 008907d0 | callee respell inside HEAD's row-local model; ruling RN558-1 |
| B3 | 008a0b10 00895ed0 | virtual class-move pilots (RN558-4) |

## Gates (batches/*/evidence)
- Leaf raw-equal 10 / 10 (objcmp); `.drectve` EQUAL 10 / 10; non-strict RELOCATION_MATCH / MATCH PASS HEAD and new 10 / 10 (B1 0x00893030 / 0x00891B20 tests
  respelled in tests/: the first pass read LINK_FAIL on HEAD's tests).
- Strict vland (vland/warncmp.txt, warn_lines.txt): SAME on 00893030 0088e4c0 00891b20 006bd890 008a0b10 00895ed0; 00891310 HEADER_POLICY -> RELOCATION_MATCH
  PASS (its one remaining RELOC_NAME line is 0x006BD890's old catalog label, relabelled by B1's catalog line); 00892030 / 008901e0 RELOCATION_MATCH PASS both,
  one RELOC_NAME line each, moved from a stand-in spelling to the PDB spelling v a propagated catalog label (RN558-3); 008907d0 HEADER_POLICY both 2 v 2, one
  line's class swapped (RN558-1). warncmp's "WORSE" on those four is the line-set compare, not a count rise.
- pk_all --leaf --addrs on every new object: no NEQ, no leaf-referenced copy; gains are NOADDR leaf=n reach=n accessors (CCountedPointer / singleton Get,
  CWorld::GetMusicManager, CEnvironment::GetSpellEffectInterpolator); 00895ed0's two GetComponent copies are in HEAD's object too.
- Definer link (EXPECT written first, link/EXPECT_link.txt): B1 HEAD 2 DUP (?Hook@T@@QAEXH@Z: 0x006BD890 with census definers 0x00410090 / 0x0044B880) -> new
  1 (the two others' own pre-existing duplicate), unit adds 0; control +1 (00893030's self). B2 / B3: 0 -> 0, control +1. Stated before the runs: unit +0 and control +1 (both met); the HEAD 2 -> 1 Hook duplicates were observed, not predicted.
- Callee pairs (callee_diff / callee_abs): differential = exactly the respelled pairs; absolute: every pair TABLE / SELF except the three new PDB spellings
  (004B0540 QBE, 006B8390, 006BD890), which the TABLE_CHANGES replaces bind.
- Table (batches/*/evidence/rederive.txt and the TABLE_CHANGES notes): B1 4 replace + 3 delete + 1 add, B2 1 replace; deletes where the new pair is already tabled
  under another witness (EndFadeScreen 0x0088E520, GetMiniMap 0x00603000, PClass CPlayerGui); apply_table --dry: misses 0, multi-target 21 -> 21.
- Census (compiled: census/cenlist_*.txt, 0 FAILED; census/old_new_spelling_census.txt): no old spelling is emitted by any other census object;
  ?Hook@T@@QAEXH@Z stays defined by 23 other gap-scan rows (a self, no table line: nothing to rewitness). Text census: the 00Dxxxxx level scripts name the
  CGameScriptInterface members through the interface (virtual, no symbol); 0x00891320 models CMusicTarget with another member.
- New selves: all in Ego_r and FableWin (character for character), none is another address's self (self_symbols / table grep). No DESCRIPTIVE line.
- Slots: no landed object binds the CGameScriptInterface slots (the 0x006E7740 emitter's object references none of the three new slot selves; its derive
  shows HEAD's own 13 missing slot pairs, R527-1: not added). The slot identities: engine/CGameScriptInterface.h slot comments (432, 480, 674), the RTTI
  placement, ret N (NF554-1) and NF542-2 (evidence/identity_NF542_2.tsv).
- Layout (clang, evidence/layout/LAYMOVE.tsv): CWorld PMusicManager_Data +0x6C, CGameScriptInterface PlayerManager +0x14 / DisplayEngine +0x0C, CWorld
  PEnvironment_ptr +0x18: SAME_OFFSET. name_gate: fewer FAIL lines on every row but 00893030 (1 v 1) and 008907d0 (4 v 4, like for like).
- Hash-keyed lists: no datum_witnesses / naming line keyed to a run row (address or row sha1). NAME_FIXES_QUEUE line 13440 (nf318) lists 0x00892030's g_obj
  binding of 0x013B8790: answered by B1. Includers: no header changed.
- Fold check: 0x006BD890 (`ret 4`) has one retail reference, the slot jmp 0x00891316, and 263 catalog entries carry the same 3 bytes at their own addresses:
  not a folded address. 0x004AFDB0 likewise one reference (0x00891516).

## Tracker (EXPECT first: tracker/EXPECT_NF558.txt; v base1, REPO_STABLE)
- t_B1: 0x0082A300 / 0x006BD890 SPLIT_CLOSED, 0x008901E0 -> agree_pdb, 0x004B0540 / 0x006B8390 split_unknown -> split_fixable (narrowings 2 -> 2),
  0x006E7270 / 0x00437CE0 / 0x013B8790 SPLIT_NARROWED. t_B2: 0x006E5660 -> split_fixable. t_B3: both pilots -> agree_pdb.
- t_ALL: agree_pdb 32,515 -> 32,520 (+5 = EXPECT), 0 NEW_SPLIT. EXPECT missed 0x013B8790's narrowing (20 -> 19, the g_obj delete); addendum in the file.

## Late checks (after the gates)
- ??_7 / ??_G / ??_E: none in any HEAD or new object of the 10 rows (batches/*/evidence/vftable_defs.txt): no definer set to gate.
- Rows / edited tests equal the gated payload sources (batches/*/evidence/rows_eq_gated.txt).
- HOLDS.tsv: of the 20 pool addresses only the pilots appear, in the NF555 bin line 214 ("NF555 virtual class moves", 10 rows): on landing B3, strike
  0x008A0B10 and 0x00895ED0 from it (8 remain; RN558-4 / F558-12 for the next row).
- Catalog / manifest: the nine other run rows already carry their CGameScriptInterface names; only 0x006BD890 is relabelled (CATALOG.tsv: auto-re-candidates
  and manifest lines; relabel.tsv).
- Datum: DATUM_WITNESSES.tsv / DATUMS.md (0x00892030 as a second PClass witness, keyed to the new row sha1).
- 0x00891310 / 0x006BD890 sibling form (RN558-5): found after the gates; NF556's landing marker (22:53Z) stopped the re-gate; the gated rows were restored
  byte for byte from the gated payloads (rows_eq_gated.txt) and the sibling form kept as drafts.
- Transcript-only evidence written out: evidence/kept/text_census.txt, xref_targets.txt, music_neighbours.txt, evidence/pdb_names.tsv, evidence/hashkeyed.txt.
- **HEAD note:** every gate ran on base 3fd30d20a9 (NF557 landed). NF556's landing started at 22:53Z, after the gates and the tracker; nothing was re-run on
  the new HEAD. NF556's pool shares no address with mine.

## Verdicts (20): ported 10, header_lane 10, held 0
- ported: B1 (7), B2 (1, RN558-1), B3 (2 pilots).
- header_lane: 00891870 00891510 004afdb0 (F558-1 / F558-2), 004b14f0 (F558-3), 004af6d0 (F558-4), 006e5660 (F558-5), 00890180 (F558-6), 006b8390 (F558-7),
  006b8310 (F558-8), 0064f7fc (F558-9 = F557-2). Each has a compile probe: C2039 against the header, or a raw-equal row-local draft whose strict grade rises
  (evidence/kept/probes, evidence/kept/sg, evidence/kept/headerlane_drafts).

## Pilots (RN558-4)
- Screen of all 26 family rows (evidence/kept/screen/cs_fam.txt, cs_fam553.txt): every CGameScriptInterface row calls LowerBound 0x0040F020 (or 0x004365B0);
  none calls only CScriptThing virtuals. I chose 0x008A0B10 (slot 480) and 0x00895ED0 (slot 432): their other callees are all agree_pdb, so F557-6 (c) does not
  arise, and keeping HEAD's row-local CThing view with LowerBound declared out of line avoids (a) / (b). Recipe: FOLLOWUPS F558-12.

## Process
- One compile job at a time (probes p1, p2; screening grades s1; job_bat B1 (first 12-row pass, then split) and B1 / B2 / B3; census + link chain; tracker
  chain; name_gate + layout), each its own background call; tracker and clang ran with no compile running. No rm / rmdir (clean.py only), no /dev/null as a
  file argument, every grade under timeout 900, no write in the repo.
- work/ was cleared with clean.py at hand-back (14 MB folder); the outputs cited are kept in batches/*/evidence, evidence/, tracker/out and tracker/keep. All 16 locks released (LOCKS.txt). orig/ re-checked at hand-back: evidence/kept/origcheck_handback.txt (taken while NF556's landing marker was up; read only).
