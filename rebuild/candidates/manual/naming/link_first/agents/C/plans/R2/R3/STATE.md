# R3 state at the pause (2026-12-24, 09:25 UTC). Nothing of R3 runs.
Base: patches and header blocks fit commit 56cd0826ed (checked together with `git apply --check`, 0 failures). The edited rows were
compiled on the headers of FullDecomp-C 873b046e9d: 1,061 of 1,061 own functions equal. On that head 00560d00 and the headers
CContainmentVolume.h and CLandscapeBackgroundTreeNode.h need a 3-way merge (merged cleanly in the trial).

## Files
- PLAN.tsv, PLAN_2.tsv: the 1,382 list lines, from the last line per row in results.jsonl, hand.tsv and the run on 873b046e9d.
- EXTRA_ROWS.tsv: 97 rows outside the list (callers and homes that must change along) and 3 parents of thin rows.
- patches/<row>.patch, patches/parent_<row>.patch, blocks/<header>.patch (88 headers). Full new texts: new/<row>.cpp, headers in tree/rebuild/include.
- KITS.tsv: DRAFT, made by script. No kit was built, linked or gated.
- tools/exp3.py writes PLAN/EXTRA/patches/blocks, tools/kits3.py also KITS (no compiling); tools/headc.py setup|run compiles on the present head; tools/headb.py compiles the head's own texts of the same rows.

## Counts (lines)
READY 772, HAND 236, OPEN 188, NONE-NEEDED 186.
- READY, notes in the evidence column (a line can have several): 549 without a note; 70 CHECK CLASS TABLE (short table or other slot name in the
  object); 33 "CHECK: new differing copy" (driver only); 62 differing copy as at the head; 103 HOME NAME (the text calls a home by a name
  the home's row does not carry yet; addresses in must_land_first); 3 WAITS (a user is not READY).
- HAND: 195 have a patch: 112 last result PART because a used name differs from its home's name (line's own change made), 41 PART because
  of a copy, 18 worse copy on the present head, 20 MovieBase rows, 4 class table. 41 have no patch.
- OPEN: 153 NOT WORKED (129 class tables, 24 second definitions), 30 per-file ?A0x names, 5 single questions.

## Not checked
- Class tables of READY rows against the head's own table; full table comparison of the 129 class-table lines.
- Rows that include one of the 88 headers were not recompiled. 5 headers change text outside an opt-in: CDisplayViewManager.h,
  CLandscapeBackgroundTreeNode.h, CTCInventoryExperience.h, NTCScriptedControl_CScriptConversation.h, fable_string.h.
- Behaviour tests were not run. Tests and oracle tables were only searched for the mangled old names, not for the C++ spelling.
- Claims come from the snapshot 685261addd, not from the present log. No link, no gate (local class models included).
- No random hand check of finished lines and no self-test of the export with a wrong row.
- Many own names are chosen by STLport form or by the only users, not by a PDB; their lines for descriptive_names.tsv are not written.

## Next, in this order
1. The 153 NOT WORKED lines. 2. HOME NAME homes, 00857e40 first (kit R3_ACTIONCTOR_1: its own edit is not written; holder A).
3. HAND lines with PART and only a callee name: decide whether a spelling outside the line blocks the row. 4. CHECK lines. 5. OWNER.tsv, REPORT.md: not written.
