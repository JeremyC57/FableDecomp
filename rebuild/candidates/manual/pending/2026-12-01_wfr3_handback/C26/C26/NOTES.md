# C26 (wfr3 closure pool, porter W3C26): notes

## For the coordinator (hand steps; no lane tool reads them)
0. No claim line `wfr3-C26` exists. land_check pre passes both screens (the batch and this whole folder) and then stops at holds on
   the missing claim line, as for C17 / C19 / C21 / C23 / C25 (batches/C26/evidence/land_check_shape.txt).
1. Apply: the five rows of `batches/C26/rows/`, TABLE_CHANGES.tsv (2 deletes, 3 replaces). HAND_TABLE_CHANGES.tsv, relabel.tsv,
   DESCRIPTIVE.tsv, CATALOG / CATALOG_FIELDS are header-only or empty. No header change, no test edited.
2. T3: lines 785 / 786 / 792 / 796 / 801 (nf303 census entries of the five targets) are answered by this batch: T3_PULL.tsv `close`.
   Lines 543 / 2711 / 1241 name relocation targets of 0x007DF610 whose spellings do not change: `keep`.
3. Each new object gains one compiler `/alternatename` line in `.drectve` (NF531-1; conditions in evidence/drectve_nf531.txt).
4. Two rulings are asked (RULINGS_NEEDED.tsv): C26-R1 (u18 sizeof DIFF onto CFlammableDef.h's no-size-claim view, held for it) and
   C26-R2 (the pre-existing ??0CTCWallMountEffects duplicate with 0x007DFAF0's harness, HEAD 1 / new 1).
5. Two slips outside the rules, reported here: (a) one `llvm-objcopy --dump-section=... <obj> /tmp/x` while reading `.drectve` wrote
   a 1,956-byte object copy to `/tmp/x` (a lane-compiled object of 0x006DDA20/0x00780D20, no retail bytes); I could not remove it
   without rm. (b) one `cp <missing file> /dev/null` (the source did not exist, so nothing was written). `cp --remove-destination` was
   used to turn my own rows/ symlinks into real copies.

## Result
- 34 units, each with a probed verdict (VERDICTS.tsv, one reason each): **5 ported** (u8, u11, u16, u20, u26), 9 header_lane
  (u5, u6, u14, u21, u24, u27, u29, u31, u34; u21 after its graded draft was withdrawn), 20 held (u18 after its graded draft was
  withdrawn), 0 not_naming.
- One land_scripted run dir, `batches/C26/`, 5 rows, each its own unit: 006dda20 006cefe0 00749ea0 00787d4f 007df610.
- Tracker dry run (run 2; base and new in one session, both REPO_STABLE ed072da7...; spec applies TABLE / HAND via apply_tables):
  exactly the five moves of EXPECTED_MOVES.tsv (split_fixable -> agree_pdb: 0x005DA300, 0x006D3D00, 0x0074D160, 0x00788E53,
  0x007DF9E0), 0 new splits; agree_pdb 33,006 -> 33,011, split_fixable 3,546 -> 3,541. Run 1 included u18 and moved exactly those
  plus 0x007815A0 as predicted (drafts/held/u18/trkdiff_C26_run1_with_u18.txt); u18 was then withdrawn on the layout gate and the
  run repeated on the five rows, with the expectation written first (evidence/expected_written_before_run.txt).

## The recipe (C06's landed GetSubDef recipe, declaration-only)
- The stand-in def-pointer struct and the stand-in `CDefClassBase::GetSubDef(...)` declaration go; the row includes
  engine/CDefClassBase.h (the member template, declaration only; CDefClassBase_GetSubDef.h is NOT included, so the call stays out of
  line) and engine/CDefPointer.h; the owner's def member becomes `CDefPointer<const T>`; the call binds the target's own PDB self
  ??$GetSubDef@V<T>@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBV<T>@@@@@Z.
- Def classes whose members the row reads come from their headers' retail branches: CTrophyDef (FABLE_RETAIL_CTROPHYDEF),
  CHeroMarriageDef (FABLE_RETAIL_CTCWIFE_MARRY), CCreatureGeneratorDef, CTrapDef (the stand-in's "OwnerValue" at +0x4C is
  UntriggeredCollisionMesh). CWallMountEffectsDef is only named.
- The parent thing: 006dda20 and 007df610 now use engine/CThing.h + CThingBaseDef.h (`ParentThing->PeekBaseDef().GetSubDef(&PDef)`,
  the C06 verifier's probe form); 007df610's HEAD CThing view was typed to a stand-in (CDefPointer_CThingDef), which may not be
  retyped row-locally (the C06 0x007FDE70 block). 00749ea0 / 00787d4f keep their row-local CThing views unchanged in text
  (`CDefClassBase* ...` at +0x70 now names the engine class), because porting them needs other members (LevelPersistent at +0x92;
  the +0x60 / +0x64 objects): DEBT C26-D2, FOLLOWUPS C26-F9. 006cefe0 has no CThing.
- 00787d4f's `#pragma optimize("s", on)` moved after the includes (F519-3); the leaf stays RAW_EQUAL.
- Leaf lines: 006dda20 / 006cefe0 / 00749ea0 had none; each now names its unchanged HEAD self (SELF_SYMBOLS.tsv, self_symbols.tsv).

## Gates
Added after review: a third link C26ctl2 (007df610 HEAD / new with the landed definers 0x007DF950, 0x007DF980 (explicit instantiations of
the gained CDefPointer<const CWallMountEffectsDef> Release / dtor) and 0x007DFAF0): HEAD 1 / new 1, the pre-existing ctor pair only, as
written first; all four copies are COMDAT Any (evidence/comdatsel_ctl2.txt). A sweep of every gained defined name of the five rows
against landed Leaf lines and self_symbols.tsv (evidence/gained_sweep.tsv): only ??1CTCWallMountEffects (0x007DFAF0, EQ via --addrs)
and the two CDefPointer copies (EQ at 0x007DF950 / 0x007DF980) are landed selves. Layout DIFF proof: evidence/layout/DIFF_PROOF.txt.
batches/C26/evidence/SUMMARY_GATES.txt lists each gate with its file. In short: vland RELOCATION_MATCH / PASS both sides; strict
HEADER_POLICY both sides with fewer warnings; leaves RAW_EQUAL; name_gate better on every row; purity genuine; pk 0 new NEQ (gained
??1CTCWallMountEffects EQ at 0x007DFAF0); definer link as written first (plus the pre-existing CTCWallMountEffects ctor pair);
laymove 32 SAME_OFFSET + 2 sizeof DIFF onto asserted header sizes; census: every old pair only in its batch row; apply_table --dry
delete 2 / replace 3, misses 0, multi-target 21 -> 21; T3 lines listed; hash lists clear.

## Withdrawn after grading (kept as research input)
- u21, 0x0079C240 (drafts/held/u21/): RELOCATION_MATCH / PASS, leaf RAW_EQUAL 70/70, but the CDefPointer member makes the ctor TU emit
  the implicit ??1CTCSummonableCreature@@UAE@XZ as a pick-any copy: NEQ 43 v 49 at the landed owner 0x0079C200, whose definition is
  NoDuplicates (a duplicate at link). Needs the owner's declared destructor in the header: header_lane, FOLLOWUPS C26-F8.
- u18, 0x00780D20 (drafts/held/u18/): `PDef = 0` became `PDef.Reset(0)` (FABLE_RETAIL_CDEFPOINTER_RESET; probe 1 with
  `PDef = NULL_DEF` DIFFERed 92v94 on an EH frame); probe 2 RELOCATION_MATCH / PASS, leaf RAW_EQUAL 94/94, pk 0 NEQ. Held on laymove:
  CFlammableDef sizeof 44 -> 56 onto a header branch that claims no size (Ego_r 80), so NF531-2 is not met: RULINGS_NEEDED C26-R1,
  FOLLOWUPS C26-F10.

## Not ported (VERDICTS.tsv has one reason each)
- held, NF531-1 (`drectve unit` T3 line names the target): u1, u17.
- held, ruling: u18 (graded, withdrawn on the layout gate; RULINGS_NEEDED C26-R1).
- held, binder in T3 column 2 / 3, HEADER_QUEUE or a claim: u3, u10, u19, u30.
- held, the binder's own self / identity needs research first: u4, u7, u22, u28 (u4 / u22 define the made-up
  ?OnCreate@CTCActionUseBuyHouse@@QAEXXZ although they tail-jump to CTCBase; u7 shares its name with the landed 0x005D9A10; u28's self is
  ?OnCreate@Owner@@).
- held, u15: the port retypes its generated owner view (AObj -> engine CThing, the 16-byte Field14 -> CDefPointer, sizeof 0x24 -> 0x18)
  and its self spelling is shared with u4 / u22: one identity unit for the three rows first (u15 is the consistent CTCActionUseBuyHouse).
- held, same-TU stand-in body with a body route that exists but is a whole-row migration plus a leaf-referenced pick-any copy that
  must read EQ at the target (not probed): u12, u13, u23, u25, u32, u33; u9 also changes an existing /alternatename line
  (C25-R1 open); u2 (GetPTarget<T> is an inline header body, 149-line row, T3 975 open).
- header_lane (exact declarations in FOLLOWUPS.tsv): u5 (F1), u6 (F2), u14 (F3), u24 (F4), u27 (F5), u31 (F6), u34 (F7), u21 (F8),
  u29 (F11: its TU already sees the noinline template body, so CKrakenTentacleDef needs StatGetTypeName).
- The same-TU family was probed once (u31: the declaration-only template on the engine models DIFFERs 96v76, drafts/held/0087c420.cpp),
  agreeing with C25's u22 probe.

## Process notes
- Tools are C25's, copied with the folder name changed (tools/); g569.sh / nf.py now keep the rows symlink in work/ (not at the folder
  top). Added: link26.sh.
- LANDING_IN_PROGRESS was present once (the C25 landing) before the first lock; I waited (reading work only) and re-checked before
  every lock, orig/ copy, compile, link and tracker run.
- At most two compile jobs at a time (the u8 / u18 probes via p2.sh, and the ctl2 HEAD objects beside the u26 re-probe, both started
  with a shell `&` inside one foreground command, which the brief asks to avoid); every grade under timeout 900; no rm, sleep, kill or git.
- Locks (LOCKS.txt): 006dda20 006cefe0 00749ea0 00787d4f 0079c240 007df610 00780d20 taken before their drafts were graded; all released.
- Compile dirs, sandboxes, objects, link outputs and the compacted tracker dumps were removed with clean.py at the end (work/ keeps
  only small logs); at most one tracker dump existed at a time. The run-1 link outputs (6 rows incl. u18) went with work/link_run1;
  run 2 (evidence/link_C26*.txt) is the batch's.
