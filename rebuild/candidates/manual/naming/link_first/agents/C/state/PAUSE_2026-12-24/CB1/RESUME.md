# CB1 resume note (pause on the owner's word, 2026-12-24 04:4x UTC)

In every shell: `source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env`. $L = this folder, $KITS = $S/codex_review/kits, W = $S/wt_cb1.
For the second tree: `export W=$L/headtree FABLE_ROOT=$L/headtree FABLE_REPO=$L/headtree PYTHONPATH=$L/t; cd $W`. Brief: $S/lanes/BUILDER_BRIEF.md. History: $L/STATE.md.
Base = the newest origin/FullDecomp-C (both trees stand on 07e865b17f, no local commit). First thing after the wake-up: `git checkout -q --detach origin/FullDecomp-C` in both trees,
`python3 $L/t/fresh.py KIT` per built kit, and check whether the readers' new names touch a row of the kit (names may have changed during the pause).

## Built kits
### C_CALLERNAMES_7 (77 rows) - stage 5548958e4cc9429efa38dff7acd1118c39fd57ce, accepted
Full gate PASSED at 07e865b17f (KIT_C_CALLERNAMES_7_GATES_PASS, log $L/C_CALLERNAMES_7.land_check.log line 358). README with the table of the six used ??_G copies (open work) copied into the kit after the gate; stage unchanged. Its run folder is deleted, wt_cb1 is clean. It waits for main's landing. Nothing left to do for it except: tell main if a reader's name change touches one of its rows.
Open work it names: three copies in 0x009ED190 (C_CONSOLE_1), one each in 0x00D823A0, 0x00E2A900, 0x00EE2DB0 (C_MOVIEDTOR_2).
### C_HOTNAMES_2 (36 rows) - stage 7b2aac08b4633598d259625775db484d42317aef, accepted by main ("then the gate without waiting for me, as long as no stage file changes")
Nothing run on this stage yet. Next, one after the other:
1. headtree clean, then `CHKTREE=$L/headtree bash $L/t/allchecks.sh C_HOTNAMES_2 > $L/ac_HN2.log 2>&1` (background; tests, local_models, thinof, pre-check, steps 4-6, usedcopies). usedcopies is new in pre56.sh and has not run there yet: look at $L/C_HOTNAMES_2.usedcopies.log.
2. After a tracker stop `bash $L/t/moves.sh C_HOTNAMES_2`. 0x00A71A40 was predicted agree_pdb and measured catalog_standin: look why.
3. Step 7b alone: `bash $L/t/step7b.sh KIT RUN OUT` (needs the objects of a run folder).
4. Fill OUTSIDE (line 82) and MOVES (line 100) in $L/k/C_HOTNAMES_2.README.md, copy to the kit, logs, cleanlogs.sh, `bash $L/t/prefull.sh C_HOTNAMES_2` in W.
Unused copies that differ (proof in README): 0x0043027A, 0x004302CD (PK_DEBT), 0x00A49C60 (in 0x00A4AA10, 0x00A4AA70). Tell main when it has landed: 0x00523540 goes back to A.
### Handed over by me, waiting for landing: C_LHNET_2, C_STRINGS_2 (HELD.tsv is main's). C_LHNET_2 not yet checked with usedcopies.py (rows must be compiled again).

## Prepared, not built (inputs $L/k/KIT/, $L/k/KIT.patch, KIT.README.md, KIT.spec.tsv; patches applied cleanly on 07e865b17f)
- C_RESIZE_1 (14 rows, $L/v12/B_RESIZE_1.lst): `mk2.sh C_RESIZE_1 --headers` (headtree). README: OUTSIDE MOVES LEFTX LOCALS + sentence that held rows of C_LHNET_2 (0x00590F0B, 0x005AC10E) and E1_CALLS_3 (10 rows) include CAppearanceModifierGraphics.h. usedcopies clean (trial objects).
- C_LAST_1 (15 rows): `--headers`. README: SELX COPIES LOCALS MOVES LEFTX + "all five copies stay equal". Comments "Was the stand-in ..." in 0x00C449A0, 0x00C5C130, 0x00BD91C0, 0x00BD9200 must not carry the old spelling (step 3b).
- C_CALLTARGETS_2 (22 rows, $L/v12/ct2.lst): `--headers --pk-debt $L/k/C_CALLTARGETS_2/PK_DEBT.tsv`, flag commit for 0x0099B9A0 (/Gr). README: OUTSIDE MOVES LEFTX LOCALS. libpk/IAudioStream.h: look whether CB2's C_LIBPK_1 landed first. usedcopies clean (trial objects).
- C_CONSOLE_1: after C_CALLERNAMES_7 landed. HAND line of ?ConsoleConsoleListContainingString@CConsole@@SI.. is cut off (must end @std@@@std@@@Z) and has no target. NEW: row 0x009ED190 joins, cure of its used ??_G copies (homes 0x00413480, 0x00413780, 0x00414FC0: destructor bodies written out). Not tried yet; the homes' destructor rows may be strong (step 6b clash).
- C_ATEXIT_2 (10 rows): when main says C_LHNET_2 landed: `mk2w.sh C_ATEXIT_2 --harmless $L/k/C_ATEXIT_2/harm`. Then C_TWICE_1 (0x005907AB, 0x005A30A1, 0x00428B10).
- C_FILLN_1 (51 rows without A's 0x005B43A2 and 0x005BA7F9; $L/v12/B_FILLN_1.lst still has both): $L/k/C_FILLN_1.patch is new (59 files, all of A's two rows still in it: take them out), .prev = the older text. Header comments say "kit B_FILLN_1": change to C_FILLN_1 (3 places).
  Open: 0x00CBFB7D has 5 used copies that differ (0x004038C0, 0x00401400 compiler helpers; 0x00429950; 0x004AA220; 0x00CD3A16), from 49 at HEAD. Final list of edits: $L/v12/cbf.keep_r13; write the row with `python3 $L/t/cbf.py $L/v12/cbf.keep_r13 FILE` ($L/v12/cbfb7d.b = original text, $L/v12/sp/ = specializations).
  Next trials (one at a time, `bash $L/t/tr.sh $L/v12/VARIANT TAG` in xt): b1 = keep_r13 + FABLE_RETAIL_MENU_BASICSTRING_SPEED_OWNER_PASS29 + fable_string.h under optimize t (its earlier form with optimize "" cured 0x00429950 and kept the row equal, but made 0x00CD36DF differ); a1 = TREE_BOUNDS_OUTOFLINE; a2 = PASS22_LIP_SYNC_SAMPLE_READ (for 0x00CD3A16). a1, a2, b1 have no valid result yet (two runs overlapped, both void).
  0x004AA220: cure by C_CUTSCENECOPY_1's opt-in in stlport/fable_map.h. Then: tests of all 51, README (@@CBFN@@ @@CBF@@ @@UNUSED@@ OUTSIDE MOVES LEFTX LOCALS, the CSExtractParameterList fault at 0x00CBFACA, held rows that include its headers: C_MOVIEDTOR_1, CFireHeartPatternDef.h 16, CScriptGameResourceObjectScriptedThingBase.h 44).
- C_MOVIEDTOR_2 (new: 0x00D823A0, 0x00E2A900, 0x00EE2DB0; ??_G copy, home 0x006E7BD0): after C_MOVIEDTOR_1 landed and with R5's result on 0x006E7B80 from main. First remove the bodyless destructor of the pointer; else engine/CScriptGameResourceObjectMovieBase.h in place of the local class.
- B's drafts in $L/bh: C_CUTSCENECOPY_1 (5), HOTNAMES_1 (55), CALLERNAMES_6 (57), _9 (37), _10 (70, waits for A's CCombatActionBase.h). Then C_ENGNAMES_2/3, C_WIDETEXT_1, C_USENAMES_1/2, C_SHADERNAMES_1.
Order given by main: CN7, HN2, RESIZE_1, LAST_1, CALLTARGETS_2, FILLN_1.

## Folders
t/ tools; k/ kit inputs; v12/ trials, lists, objects (cx = trial objects, cx7 = CN7, cx2 = HN2); bh/ B's hand-over; xt/ trial tree (own git, base 04b8549531) with C_FILLN_1's texts and 18 flag lines, uncommitted (saved in the patch); headtree/ second worktree; v4 v5 older drafts (ENGNAMES, USENAMES); out/KIT builder output.

## Open questions and claims to ask
- C_CONSOLE_1: claim check for 0x009ED190 after CN7. C_MOVIEDTOR_2: claims for its three rows (they are CN7 rows now).
- Headers per later kit: HOTNAMES_1 (CAFile.h, CDefPointer.h, CTCExplodingObject.h, CVertexShaderInput.h, new CVertexStreamConverter.h, N3DPrimitive_CVertexShaderInputAnimated.h / Static.h), CALLERNAMES_6 (CMapInfo.h), _9 (CTCInventoryAbilities.h, new CTCInventoryTrade_ComponentMapFinds.h), _10 (list in B's draft).
- No line with owner C may be left for 0x0099B510, 0x0099EBF0, 0x0099EAE0, 0x0099EC30 after my kits (`python3 $L/t/who.py`).
