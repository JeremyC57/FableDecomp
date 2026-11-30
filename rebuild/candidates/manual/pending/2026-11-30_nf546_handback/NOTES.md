# NF546 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF546. Lock owner NF546.
Tools: NF544's tools/, hptools/, hp18tools/, tracker/, input/ copied (agentNF544 -> agentNF546, W501_OWNER NF546). New: tools/screen546.py
(pre-move text filter of NF544's verdicts; superseded), tools/screen546b.py (screen544 rerun after HEAD moved, agents NF524..NF545, own
locks NF546), tools/genclone546.py (Clone-family ports on the landed 0x00961A70 prelude), tools/genvm546.py (member-row ports: header
switches + includes + the orig body with listed substitutions).

## HEAD
- Reading only before "HEAD moved" (no compile, no base, no orig/, no lock). "HEAD moved" (12a3004075, NF543 + NF544 landed, agree_pdb
  32,362); marker absent. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,362 = the coordinator's figure. orig/ copies taken after the
  move (work/orig_all: 229 candidate sources + tests). None of my rows' sources names an old spelling of r29/nf543_544_spellings.tsv.
- 0066a880 was locked, probed and held (F546-7); its lock released. Every other lock is a run-dir row (released at hand-back).

## Screen (item 1)
- screen546b.py (screen544 rerun on 12a3004075): P5a pool 1,330, pass 943 (drops: t3col 352, t3q 348, in_flight 68, agents NF524..NF545 44,
  not_open 9, holds 7, hq 5, hold 2). hdrtest544 + --swap on the pass set: pass_hdr_new 249 (229 flip to hold_header_old under the swap,
  12 manual_hdr_other, 8 stay pass_hdr_new: the nested / namespace moves the text test cannot see, skipped), pass_nodecl 651.
- Ownership: klass < "CF"; empty klass only with header < "CF" (89 to NF545). Mine: 874 rows; discriminating pass_hdr_new 229
  (evidence/screen/pool546.tsv, with each row's reloc_bindings line count: 166 of the 249 have none).
- Taken first: the families whose header has a landed includer with the same opt-in (advisor): the CCreatureAction Clone rows (26, NF425's
  leftover CLONE_INLINE rows; the landed 0x00961A70 prelude), the CCombatSequence GetName rows (9), then single members (P2).

## Run dirs (30 rows, all full gates)
| run | rows | units | agree_pdb (tracker) | table |
|---|---|---|---|---|
| P1 | 13 Clone + 9 GetName | own | +22 (t_P1b 32,384; t_P1n without the adds 32,384) | 46 slot adds (RULINGS_NEEDED NF546-1) |
| P2 | 4 PeekName, IsOpen, IsUsingAnimationMovement, 2 OnAnimationLoaded | own | +8 (32,370) | none |
ALL (t_ALLb): 32,362 -> 32,392 (+30) = the 30 EXPECTED_MOVES (rtti_identified -> agree_pdb), plus 46 agree_pdb slot-add targets changed only
in binding fields; 0 NEW_SPLIT; spellings 1 -> 1 everywhere (tracker/out/trkdiff_*.tsv; EXPECT first: tracker/EXPECT_NF546.txt).

## Gates (evidence/ in each run dir)
- vland strict (LANDVERIFY_STRICT_HEADERS=1) HEAD HEADER_POLICY (30/30) -> new RELOCATION_MATCH / MATCH PASS (30/30; P1's three GetName
  rows with their edited tests/: the HEAD tests declared the non-virtual member and link the row). Non-strict: HEAD and new PASS 30/30.
- Leaf raw-equal 30/30 (objcmp); .drectve EQUAL 30/30. objcmp: the self swap, plus (Clone rows) the class's ??_G / implicit copy-ctor /
  base ??0 ??1 ??_G ??_7 pick-any copies the header chain emits (the landed Clone rows emit the same set).
- pk_all --leaf --addrs (new): no NEQ copy, no reach-y copy that is not EQ; every gained copy with a table address reads EQ (??_G of
  BriarRoseShotFarInto, CombatIdle, DragonHoverOutOf, ScreamerAdvance / BackOff, BuildUp*); the others NOADDR leafref n / reach n. No
  gained symbol is in reloc_bindings except the base ??_7 data lines (below). So no leaf-referenced NEQ copy anywhere: nothing for
  land_check's pk stage to stop on.
- Vftables (P1 Clone rows): witness501s slots_obj + derive (cn_P1 v ch_P1); tools/slotchk546.py against labels_rtti_port: every emitted slot
  names retail's member and class (own overrides exact; base slots at CCombatActionBase / CCreatureActionBase targets whose self is still a
  stand-in: R527-1 debt, the same pairs the 136 landed Clone emitters carry). Two branches of the Strafe headers emit identical
  ??_7CCreatureAction_StrafeForward / StrafeBackward / TrollWhackGroundBase slot lists. 0x0066A880 failed this (F546-7).
- Callee pairs (witness501s grade_src): P1 only 0x006F8640 / 0x008CEEE0 swap the stand-in ??0CBase_0062f3b0@@QAE@ABU0@@Z for the real
  ??0CCombatActionBase@@QAE@ABV0@@Z at 0x0062F3B0 (tabled; the stand-in line's witness is 0x006F8560, not mine, and 44 sources still use
  it: it stays); P2 none. Absolute: every new pair tabled (callee_abs.tsv).
- Old-spelling census (work/cen_c1: 249 HEAD sources naming any P1 / P2 class, 0 failures; evidence/census_c1_selfs.tsv): no landed object
  references or defines any old self; no landed object defines any new self (the vftable emitters reference them: 6 objects).
- name_gate: HEAD FAIL(2..5) -> new PASS for all 30.
- Layout (layout541 + LAYOUT_MANUAL.txt): FIELD_MOVED = the base chain / truncated views only (NF531-2); every member a body reads at its
  HEAD offset; header sizeof asserted; Clone sizeof equal.
- Identity: each new self = the RTTI-port label and the rec rtti field of its address (evidence/rtti_identity.tsv: 30/30 EQUAL), and is in
  the Ego_r + FableWin name sets (one-PDB: 0x008B4A20).
- T3: no run-dir address in T3_PORT_QUEUE (any column). HOLDS / HEADER_QUEUE / claims / locks: none (screen). Hash-keyed lists: none.
- Definer link (EXPECT stated before each control: evidence/link/EXPECT_link.txt + strongdefs.txt): P1 unit2 (22 HEAD v new row objects +
  46 HEAD emitters: every census object that defines a symbol a P1 new object defines, incl. the base-class census work/cen_c2, 67
  sources, 0 failures) adds 0 (HEAD's 16 duplicates among the emitters are identical in both sets); control2 +1 = the planted self, as
  stated. P2 unit +0, control +1 as stated. The table-bound base ??_7 lines a P1 object gains (StrafeForward 0x0127FC84 / StrafeBackward
  0x0127FDCC / TrollWhackGroundBase 0x0128E0EC / BuildUpDivineWrathSpell 0x0127E8D4 / BuildUpUnholyPowerSpell 0x0127EE44) are each defined
  by their landed witness (0x008BFCE0 / 0x008BFD40 / 0x00907F50 / 0x008BD170 / 0x008BD2E0, census D) and others.
- Table (P1): 46 own-vftable slot adds (RULINGS_NEEDED NF546-1, with the measured fallback); 13 base-only and 6 ??_E pairs not added.
  apply_table --dry: add 46, misses 0, multi-target 21 = 21. No line a row witnesses fails to reproduce (the three ??_7 lines of
  0x006F86E0 / 0x00953CC0 / 0x006F8640 reproduce). P2: no table line witnessed, none changed.

## DEBT
- The HEAD tests of 19 P1 rows and 5 P2 rows are self-contained (they copy the old models and never link the row): kept (RHP30-2).
- The emitted vftables' base slots at CCombatActionBase / CCreatureActionBase targets whose self is a stand-in (slotchk546 STANDIN, 8..22
  per vftable) are R527-1 debt (the landed Clone emitters carry the same pairs); they land with those targets' respells.
- The stale descriptive comments copied from the HEAD rows (e.g. "Grade: landed", the CBase_0062f3b0 retail-bytes note) are kept verbatim
  above the port note; the rows were gated as they stand.

## Item 2 (F544-1..11, F544-13): not attempted
- Budget went to item 1 (the brief's order). Cheapest next unit (advisor): F544-13 (0x00AA9AD0 / 0x00ABFBF0 with the six slot emitters;
  0x00AAAA60 / 0x00AC0FC0 also sit on F544-15, not mine: touch them only for the row-local slot respell). FOLLOWUPS F546-9.

## Close-out
- Locks: the 30 run-dir rows released at hand-back; 0x0066A880 released when held (LOCKS.txt). orig/ (30 sources + 30 tests) cmp-equal to
  the tree at release; nothing under rebuild/src, rebuild/include, rebuild/oracles, rebuild/tests newer than base1; marker absent.
- Superseded tracker sandboxes (t_P1, t_ALL) cleared with clean.py; base1, t_P1b, t_P1n, t_P2, t_ALLb kept for the compare.
- Stop rule: 30 rows ported (>= 15): the half is not exhausted (229 discriminating pass_hdr_new rows, 199 not probed).

## Process notes
- One mistyped no-op command (`python3 -I -B .../naming 2>/dev/null` on a nonexistent path inside my folder) ran during the seq probe
  rerun; it wrote nothing. Nothing was written outside my folder; no git, no rm, no sleep.
