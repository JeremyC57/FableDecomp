# NF550 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF550. Lock owner NF550.
Tools: NF548's tools/, hptools/, hp18tools/, tracker/, input/ copied (agentNF548 -> agentNF550, W501_OWNER NF550; NF548's EXPECT files
cleared with clean.py). New: tools/screen550.py (screen548 fork: agents NF524..NF549, own locks NF550, the F548-1 / F544-1..11 / item-3
addresses whitelisted because NF544 / NF548 name them only as unprobed in FOLLOWUPS: NF542-1), tools/gsrcflags550.py (witness501s grade_src
with the catalog flags; 0x00439070 needs /d2inlT63), tools/job_i3flags.sh, tools/job_trk550.sh. laymove548.py for the class-move layouts.

## HEAD
- Read and drafted only until "HEAD moved" (c520c13128, NF547 + NF548 landed, agree_pdb 32,431).
- Marker absent before base1, before the orig/ copies and before the tracker runs (checked each time); the locks were taken after
  HEAD moved without a separate marker check each time. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,431 (= the coordinator's).
- Old-spelling re-grep (after HEAD moved, as asked): no row source or test names an old spelling of r29/nf547_548_spellings.tsv, and no new
  object defines or references one (llvm-nm of the 8 new objects against the file's old column).

## Screen (item 1)
- screen550 on c520c13128: P5a pool 1,330, pass 883 (work/pool550.tsv, evidence/screen/pool550.tsv). All 49 F548-1 rows pass; 0x004A9210 reads
  `holds` (HOLDS line 175, answered by I3).

## Run dirs (8 rows; all full gates, R521-2)
| run | rows | units | tracker (expected) | table |
|---|---|---|---|---|
| G1 | 00993e50 00aae4d0 00aae920 009bef50 009cc3b0 009cbf10 | own | +5 closed; 00993e50 narrows 3 -> 2 | none |
| I3 | 00439070 004a9210 | one unit (00439070) | +0; 004a9210 narrows 3 -> 2 | none |

Tracker (EXPECT stated first, tracker/EXPECT_NF550.txt; catalog lines first): t_G1 32,431 -> 32,436 (5 SPLIT_CLOSED, 1 SPLIT_NARROWED);
t_I3 32,431 (1 SPLIT_NARROWED); t_ALL 32,436 (+5: 5 closed, 2 narrowed). 0 NEW_SPLIT in each (tracker/out/trkdiff_*.tsv). Rows that do not
close, and why: 00993e50 / 004a9210 keep a table line witnessed outside the run (DEBT below); 00439070 is already agree_pdb.

## Gates (evidence/ in each run dir)
- vland strict HEAD -> new: G1 HEADER_POLICY -> MATCH / RELOCATION_MATCH PASS (6 / 6); 004a9210 HEADER_POLICY -> MATCH PASS; 00439070
  HEADER_POLICY both, the same SHARED_HEADER_AVAILABLE warning lines HEAD and new (not worse; its pk_n is clean, the strict-debt check).
- Non-strict vland: PASS HEAD and new, all 8 (G1's 009bef50 on its rewritten test, tests/009bef50_test.cpp; every other row on its HEAD test,
  which is self-contained).
- Leaf raw-equal 8 / 8 (objcmp): 15, 71, 71, 43, 83, 20; 00439070 2613 (with /d2inlT63), 004a9210 39. .drectve EQUAL 8 / 8.
- pk_all --leaf --addrs (new): no NEQ copy anywhere. Gained copies with a table address read EQ (?EntryExists@CBankFile@@QBE_NK@Z at
  0x009CC190, 57 bytes, leafref n / reach n; not a sole definer: the census definer 0x009CEC60 already emits it and was in the link, and
  0x009CC190's own Leaf is the CBankFile_Retail spelling); the others are NOADDR leafref n / reach n (header inlines, the TU-local anonymous helpers).
- Vftables: no row's new object emits a vftable (llvm-objdump: 0 ??_7 in all 8), so no slot or ??_G definer set applies; witness501s
  slots_obj / derive: 0 missing slot pairs.
- Callee pairs: differential 0 in both runs (G1 callee_diff.tsv; I3 callee_flags_00439070.tsv: 71 distinct pairs HEAD = new from the
  flagged grades). Absolute: every pair tabled (G1 callee_abs.tsv; I3 callee_flags_00439070.tsv, column `table`, all y).
- Table re-derive: every line a row witnesses reproduces from the new object: 009bef50's EndRender@CRenderManagerCore line; 00439070's 38
  lines (flagged grade). No TABLE_CHANGES or hand lines.
- Layout (LAYOUT_MANUAL.txt for 00993e50 / 00aae4d0 / 00aae920): class-move rows SAME_OFFSET (laymove548: 004a9210 ScreenFadeOutInfo
  Active / Opening / Closing; 009bef50 PRenderManager / D3DDevice / Rendering / CanBeginRender; 009cc3b0 Size /
  RuntimeData / PackedValid; 009cbf10 BankFile_Data); 00aae4d0 / 00aae920 / 00993e50 read no data member (this passed through / vtable
  slot 4); 00439070 SAME_FIELDS (layout541, sizeof 824).
- name_gate: G1 FAIL -> PASS (6 / 6). 00439070 FAIL both (name_gate grades without /d2inlT63: DIFFER 2692 v 2613, like for like); 004a9210
  as NF548's A2.
- Definer link (EXPECT stated before each control, evidence/link): unit +0 in both runs (G1 with census definers 00996be0 009bf350 009cec60
  00a4fe60; I3 with 00435530 004a2f10 004a3740 0064401c 00648820 006495a8 006d0830 006d1e30 007ec710). Controls: G1 +1 (the planted copy's
  one strong definition); I3 +2 (the planted copy's strongdefs line names two strong symbols, PeekGuiDef and the leaf; the tool's EXPECT text
  counts the line, the count field is 2).
- Old-spelling census (compiled, work/cen_g1a / g1apk / g1b / g1c / g1d / g1e / i3, 0 FAILED): every old self is defined only by its own row
  and referenced by no other landed object, except ?GetNextOccupiedSlot@CCategory_Retail@@QAEJJ@Z (U in 0x005BF24A): 0x005BCF61 held
  (F550-1). No table line binds any old self.
- New-self census (evidence/census): ?WriteUBYTE@CDataOutputStream@@QAEXE@Z is emitted pick-any by 0x00996BE0 (pk EQ at 0x00993E50): a
  strong self adds 1 duplicate (link_strongform.txt), so 0x00993E50 uses the pick-any form (RULINGS_NEEDED NF550-1). No header defines
  FABLE_RETAIL_CDISPLAYENGINE_ISSCREENFULLYFADEDOUT itself (grep of rebuild/include), so the source-token census covers every emitter. ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ: HEAD emitters 0x00439070 (NEQ, 45 bytes),
  0x006D0830 / 0x007EC710 (EQ, 39 bytes); after I3 only the two EQ copies remain (00435530 does not emit it). Every other new self is only
  referenced (U) by landed callers.
- Identity: every new self is in the Ego_r + FableWin sets and is the spelling the table already binds to the address from a landed caller
  (0x00AAF650, 0x00A4EBB0, 0x00A4FE60, 0x00F38930, 0x009CEC60, 0x009D56C0, 0x004A2F10). No descriptive names.
- Hash-keyed lists (datum_witnesses, einit_anchors, einit_thunks; fold_list, descriptive_names): none names any of the 8 rows, so no
  replacement line (0x00439070's row_sha1 changes, but it has no keyed line).
- land_check screen and results stages (emulated, read-only): pass for G1 and I3.
- T3 / HOLDS / HEADER_QUEUE / claims / locks: no T3 line names a row in columns 2 / 3; HOLDS line 175 (0x004A9210) is answered by I3; HOLDS
  line 54 lists 0x00439070 in column 1 (F550-12, lander's call); no claim; locks NF550 only.

## Item 3 (I3)
- 0x00439070 spells `IsScreenFadeOut() && GetScreenFadeOutAlpha() == 255` in place. Retail inlines that alpha form here
  (0x00439395..0x004393B2), while 0x004A9210 is the Active / Opening / Closing form; FableWin's GetScreenFadeOutAlpha COMDAT 0x01A7EB70 sits
  in this TU's run, IsScreenFullyFadedOut's 0x01B389F0 does not. The leaf stays raw-equal 2613 under /d2inlT63 and the object no longer
  defines IsScreenFullyFadedOut (objcmp: pickany -> -). BED_GLOBAL_UPDATE was not used (it would put the member-test body in the leaf).
- 0x004A9210 is NF548's held_rows/A2 row (cmp-equal to the pending copy) with one comment line added naming the unit.

## Held
- 0x005BCF61 (F550-1): probed clean, held for the 0x005BF24A old-spelling reference; held_rows/H1; lock released.

## DEBT
- 0x00993E50 / 0x004A9210: row-carried / header inline bodies emitted pick-any (NF535-1 form); that retail compiled them inline is unproven.
- 00993e50 and 004a9210 stay split (2 spellings) on table lines witnessed outside the run that landed objects still reference:
  ?WriteUChar@CDataOutputStream@@QAEXE@Z (0x00A8E710; also U in 0x00A4BEB0 / 0x00A8E770 / 0x00A8FD40) and
  ?IsScreenFullyFadedOut@CDisplayEngine@@QAE_NXZ (0x00644179 / 0x0064401C / 0x006441BE). Each closes when those callers bind the PDB spelling.
- HEAD tests of seven rows are self-contained (model the old types, never link the row); kept (RHP30-2).

## Stop rule
8 rows ported (6 G1 + 2 I3), fewer than 15: stop. Reasons, by item:
- Item 1: of the 49 F548-1 rows, the class_move-only / const ones were taken first; 6 landed, 0x005BCF61 held (F550-1). The other cheap ones
  each need a header declaration or a callee identity first (F550-2..9): the table-bound family below CF is now mostly blocked on the
  header lane, not on respells. The ??0 / ??1 and callconv / type_model re-authors were not reached.
- Item 2: F544-7's four ctors have no per-class header / ctor declaration (F550-10); F544-1..6 / 8..11 not attempted (F550-11).
- Item 3: done (I3).

## Departures / process
- laymove548.py (a clang tool) ran once while the chain job (link / vland compiles) was running in the background: a breach of "never run
  a clang tool beside a heavy compile". Its output (SAME_OFFSET 8 / 8) does not depend on the compile; no other overlap.
- G1 was rerun once (job_bat) after 0x005BCF61 was moved out and 0x00993E50 was rewritten in the pick-any form; the first run's outputs were
  cleared with clean.py.
- 0x00439070's grade_src pairs come from tools/gsrcflags550.py (grade_src plus the catalog flag), since witness501s grade_src compiles
  without /d2inlT63 (its h_I3 / g_I3 grades read DIFFER 2692 v 2613 on both sides).
- Nothing was written outside my folder: no git, no rm, no sleep. Every grade ran under timeout 900, one compile job at a time.
- Locks: the 8 run-dir rows, released at hand-back (LOCKS.txt); 0x005BCF61 released when held. orig/ was cmp-equal to the tree (8 / 8,
  sources and tests) before release.
