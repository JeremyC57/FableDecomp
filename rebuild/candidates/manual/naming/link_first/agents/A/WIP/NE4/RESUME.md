# NE4: resume point (paused by main, 2026-12-23; main wakes me with a message)

Rules: the brief 2026-12-23_GEN6_NE4_LK2.md. Tools and lessons: STATE_NE4.md (same folder). Claims: p7_inflight/NE3.txt, all kept.
Open claim request: lanes/NE4/CLAIM_REQUEST.txt, four funclets 01210ce0 01210d00 01210d20 01210da0 (SYSTEM_LIST_1).

## Done
Handed over: see STATE_NE4.md, last lines (NE3_ITEM_LISTS_1, base 5181238fad). Leave that kit untouched.

## Next, in this order; each is built after the one before is on origin
Per kit: restore.sh, detach to origin/FullDecomp, overlap.py A, edit.py, git diff > edits.patch, restore.sh, ST=<NAMES.tsv> inputs.py, two.py, fill.py, census_fill.sh, run_kit.sh.
After it: vtk.sh, extra.py, vtk.sh + vthead.sh, accept.py, afteraccept.sh. New class tables enter as "- -> agree_unverified": add them to EXPECTED_MOVES.
1. BANK_LISTS_1 (93 rows): written; inputs.py waits for ITEM_LISTS_1 on origin. Eight home changes for main, inline proof in README_draft.md. Selections of ALL its rows not measured yet.
2. ATMOS_1 (60 rows, 28 funclets): written. One home change (00c2cfe0). seldiff.py measured only a part of its rows (old objects are gone): measure again on the build.
3. EVENT_LISTS_1 (31 rows, 8 funclets): written. Eight home changes stated; 23 more rows change selection (seldiff.log, README).
4. ATMOS_2 (22 rows, 13 funclets): written. 20 rows measured, no selection change.
5. BANK_CLASS_1 (146 rows, 82 funclets; tree lanes/NE4/bcT, base tree a2T): written. Open: run late.sh once more (last header change: CSoundSystemList constructor takes PKCTRAllocator*; four tests rerun, the rest not), README marks BASE MUTN MOVES ROWN. Six selection changes for main.
6. SYSTEM_LIST_1 (21 rows, 4 funclets; tree lanes/NE4/slT): written, 21 rows equal, tests pass, 39 wrong bodies all caught. Four home changes stated, 12 more rows change selection. README marks BASE MUTN MOVES.
7. The 32 registry rows, one kit: only the table is there, REGISTRIES/regtab.txt.
Then SYSTEM_INIT_1 (finding in STATE_NE4.md; needs claims), ITEM_TABLE_3 (ITEM_TABLE_3/, ITEM_TABLE/NOTES.txt), the rest of the list in STATE_NE4.md.

## Selections (found 16:25)
HOME_CHANGE.tsv is only checked for the rows it names. `seldiff.py FOLDER OLDFMT NEWFMT` lists every row whose own function goes from NODUPLICATES to ANY. Run it for every kit and put the full list in the README and the message to main; never write "no home change" without it.

## Report to main when awake
respell_batch.py: site_options(...) near line 800 lacks the `if target` filter of line 790 (patch with test); it also does not add class-table names that HEAD has no binder for.

## Answers of the coordinator (2026-12-23 16:33), read before going on
- NE3_ITEM_LISTS_1 is accepted and queued (8fb4d20c2b), with the 32 VT_ACCEPT lines: the two stores (0x00C0A499, 0x00C0A4D9) and all 36 slots were read again in Fable.exe.
- The two constructors 0x00C0A490 and 0x00C0A4D0 are functions the catalog does not know. Make rows for both in one of the next kits; then the tables have a landed owner.
- Selection changes: template members and ??_G / ??_E only in the README. A written inline function (for example 0x00C0F000) needs the coordinator's MAY list first: hand the list over with the places where retail has it inline. The gate now reports every change itself (step 7d, SELECTION.txt); it does not stop.
- The four funclets 01210ce0 01210d00 01210d20 01210da0 are claimed for you.
- Waiting for the machine: you will get a message.
- 0x00C123B0 is done by account B (CPooledResource::Deactivate 0x00C26580); not yours any more.
- NE3_ITEM_LISTS_1 landed a0565b2b09.
- 0x00C17400 (yours) must call 0x00C17740 as ?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ, not ?GetChecked@CBankDataOwner@@...; finished text by B: agents/B/state/FOR_NE4/00c17400.cpp. B lands 0x00C17740 itself; do this row early, in the bank class kit.
- 2026-12-23 17:40: 0x00C17400 is account B's now (kit K_LIBPK, with 0x00C17740 and 0x00C37C90 0x00C379F0 0x00C37F10 0x00C37F20). Do NOT do it; the note above is void. Take it out of the bank class kit; if the class name (CStreamSoundBank) matters there, bind B's landed name.
- 2026-12-23 17:50: CStreamSoundBank (class of table 0x012B25A8, now CScriptHost) stays on NE4's list as ONE change: libpk/CScriptHost.h with all its rows, 0x00C17400 included, after K_LIBPK (account B) has landed. This replaces the 17:40 line's last sentence.
- 2026-12-23 17:56: 0x00C362F0 0x00C36260 0x00C36270 0x00C36690 0x00C366A0 and libpk/CAllocateVisitor.h are account B's (K_LIBPK). Do not edit them.
- 2026-12-23 18:54: B's open name 0x00C17640 waits for the caller 0x00C08D40 (your CStreamSoundBank change): it closes one of B's 520 names, so do it first after K_LIBPK has landed.

2026-12-23 22:18 (main): 00c2ed90, 00c2edf0, 00c3b7a0 went to account B (B_LIBPK_1), which also names 00c3b7a0, 00c3b840, 00c3b850, 00c3b960, 00c3b970 after libpk/CBankProcessor.h. MORPHABLE_1 has 00c30550 (calls 00c3b840) and 00c30640 (calls 00c3b960) with stand-in classes: once B_LIBPK_1 has landed, bind B's names there and rebuild the kit.
09:40 THE WHOLE LANE WENT TO C (one editor at A, owner). Do not wake NE4 for these kits.
