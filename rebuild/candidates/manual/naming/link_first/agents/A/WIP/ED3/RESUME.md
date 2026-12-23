# THE LIST WENT TO ACCOUNT B (owner, 2026-12-23): 1,133 rows, see name_risk/research/editors/TABLES_TO_B.md. ED3 has no rows left; do not go on with the steps below.

# ED3: where I stopped (2026-12-23 16:50 UTC, paused on main's word)
Nothing of mine runs. Worktree $S/wt_ed3 is clean at df5e062e11. `. $S/lanes/ED3.env` first.

## Done
- **E3_CTCTAB_1** (31 component rows, class tables only) is finished, all checks pass: $KITS/E3_CTCTAB_1. Inputs: E3_CTCTAB_1/ here. Second kit only after main's review.
- **Gate patch (step 4b, includers passed by their object)**: GATE_EQOBJ/eqobj.patch (applies at df5e062e11), its test 28 of 28 (test_eqobj.log). NOT done: the full gate run of the UI kit with and without the patch, so it is not ready to merge.
- **H1 headers**: main approved four kits in the order UI, CTC, ACTION, AISTATE (STATE_ED3.md has the conditions). HDR_kit_rows.tsv = the 3,128 rows and their kits, HDR_text_differs.tsv = equiv_check.py output (118 of its rows
  are no longer affected, see CTCDriverBase.h here), HDR_objects.tsv = objects compared so far: UI complete (357: 254 equal, 49 equal but for $L labels, 54 really differ, 0 compile errors); the others only begun.

## What comes next
1. Read main's review of E3_CTCTAB_1.
2. **Question to settle before any header kit**: gate step 6 refuses a table that is less wrong but not right ("cure it or leave it"), and a header kit cannot leave its includers out. VT_hdr_ui.tsv: of the first 13 of the 54 UI rows 11 STOP, all
   because the landed row at the slot's address has a stand-in name (e.g. 00543a80 ?vfunc_92@CClass_00543a80@@UAEXXZ, 00540e10 ?ProcessEvent@CDynamicList@@QAEXH@Z), none because the new slot is wrong by the PDB.
   My proposal: rename those homes in the same kit (they are in RS2 F_FUNCTIONS / HAND_NAMES or can be added), VT_ACCEPT.tsv only where a rename must wait.
3. Finish VT_hdr_ui.tsv: `bash vtall.sh $L/ui_diff.txt $L/vt_ui.tsv $L/t/0 new.obj` (resumes, 41 rows left). Then build E3_HDR_UI with all 357 rows (MODEL.tsv = all of them).
4. Finish the object comparison: `python3 cmpinc.py $L/order.txt $L/all.tsv $L/tree/include` (resumes; 1.4 s a row on an idle machine, much slower under load). $L/tree/include = HEAD's headers with the 106 new ones; bring it up to HEAD first.
5. More table kits from VT_rows.tsv (vtgate2 on RS2's finished objects, 129 rows done: 73 OK, of them 31 used; 1 BETTER; 55 STOP). OK rows go through as they are. STOP rows need the home's rename, or a class
   that has retail's members, so that the ??_G copy in slot 0 is right. `bash vtall.sh $L/vtrows.txt $L/vtall.tsv` goes on (1,321 rows in all). pickfree.py lists rows that reach no H1 header (292 in R_ACTION / R_CTC).
6. Rows with extra orders: STATE_ED3.md (00800b90, 004d959d, 00854500, 00854540, 0093afc0, 007865e0). RS4 EDITS lists 00854500 / 00854540 as COPY_HAND; read that before using RS1's edits.

## Tools here
tabkit.sh KIT ROWS TEXTDIR (build), fintab.sh KIT (all checks), effect.py (what the objects change), slothomes.py (slot name = own name of the landed row there), vtall.sh, cmpinc.py, pickfree.py.
newundef.py ROWS OBJDIR (new names without a landed row): run it for every table kit.
A ??_G copy that changes in a reached table: if the landed row at its address has a stand-in name, rename that row in the same kit; else book it (NOHOME_BOOK.tsv; nohome_book.py is an example).
## Taken out of kit 1, each with its partner for the next kit
006cc170 + 006cd7f0, 0077f570 + 0077fed0, 007b5b40 + 007b62e0, 007cc7d0 + 007cc990 (homes take ??_G<class>@@UAEPAXI@Z, texts in RS2 rows/ as thin rows; "thin of" rows need the parent's edit, see D_DELETING_DTORS);
0074aa00 + 0074ab00 (takes ??1CTCCreatureGenerator@@UAE@XZ) + 0074dd90 (its ??_G). The four bookings made for the first try are in NOHOME_BOOK_four_rows.tsv, not to be used while the homes have stand-in names.
**Never call a script here without its arguments** (I did once, see the hand-over); tabkit, fintab, strict, handover, vthead, vtk and pkgate now refuse. vtall, census_fill and restore have no such check and delete nothing.
- main: row 0x005EDA20 (CTCTavernGame::QuitMidGame) belongs to account B now (kit B_IPTR_1): leave it out of my kits.

## Answers of the coordinator (2026-12-23 16:55), read before going on
- E3_CTCTAB_1 is accepted and queued. Put the path step (full scratch path -> $S in all logs) into fintab.sh, as ED1's and ED2's scripts have it; ship.sh refuses a kit without it.
- Ruling on tables that are better but not fully right: (a), the landed row with the stand-in name is renamed in the same kit, with its callers. (c), a small kit of its own first, where the rename reaches many callers outside the header's includers. (b) only for a row that another account or editor holds: then ask for the row first; an accept line needs the improvement-only proof of EXTRA_RULES.md.
- Gate patch: finish the comparison (UI kit gated once with and once without) before it is merged. The coordinator runs its tests again then.
- Give honest times: measure one family, then say it.
- Both slips are understood; nothing in the shared kits folder is damaged (checked: file counts of the five queued kits). 0x005EDA20 needs no header change (B uses the landed branch of engine/CTCTavernGame.h).
- From ED1: 0x004E3C6E is ~CTCContainer and waits for your CTCContainerRewardHero.h; 0x008FCF30 is CAIStateGroupBase::UpdateMain, 0x008FCF50 ClearTerminateFlag, both need a line in your AI state header. The leaf classes CTCCameraPointFixedDolly, -Track, -FixedPoint and -Scripted have no shared header; one with their type constants would let four rows drop their local class.
- Waiting for the machine: you get a message.
- 0x00750E20 (CTCExplodingObject::OnDie) went to account B, kit B_HOTNAMES_1.
- E3_CTCTAB_1 landed 9d67ad3633.
