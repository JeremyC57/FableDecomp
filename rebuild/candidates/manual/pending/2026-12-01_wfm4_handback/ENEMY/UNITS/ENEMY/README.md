# Unit ENEMY (wfm4, porter WM4ENEMY): owner port of 0x0076D810 std::find_if, so the new row 0x0076CCE0 opens no split

**One landed co-row, 0x0076D810. No header change: `HEADERS/` is empty and `HEADERS_ENEMY.diff` is 0 bytes.** Land this unit with land_all first, then the new row 0x0076CCE0
(`../../NEW/`) with verify_and_land.
- The new row's object is a separate TU, and the unit changes no header, so its grades hold unchanged on top of the unit.
- The tracker dry run applied both together (`evidence/tracker_compare.txt`).

## Why this unit exists
- 0x0076CCE0 CTCEnemy::IsEnemyOf calls `std::find_if(AllyThings.begin(), AllyThings.end(), CIsIntelligentPointerToThing(thing))` on its
  const member list, and binds the instance at 0x0076D810 as
  `??$find_if@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@...@std@@@std@@VCIsIntelligentPointerToThing@@@std@@YI...`.
- The landed owner 0x0076D810 (hand354, 2026-10-24) modelled the list, iterator and predicate locally. Its self was therefore
  `...U?$_Nonconst_traits@...UCIsHeldThing@@...`: a made-up predicate class and the wrong iterator constness.
- FableWin.pdb names the instance 0x02607A60 `??$find_if@V?$_List_const_iterator@...@std@@VCIsIntelligentPointerToThing@@@std@@YI...`:
  a const iterator, the CIsIntelligentPointerToThing predicate, `__fastcall`. The predicate also appears at ctor 0x02607270 and
  operator() 0x02607FA0. Ego_r carries the `_Find_if` twin 0x0077B9D0.
- Landing the row alone opens a split: tracker control, 0x0076D810 split_unknown with 2 spellings
  (`evidence/tracker_rowonly_control.txt`). R-WFM4-2 says to respell the owner in the same unit.

## The port (rows/0076d810.cpp, tests/0076d810_test.cpp)
- **Source.**
  - Seven opt-ins (the subset of IsEnemyOf's that these headers need).
  - fable_string.h, engine/CThing.h, engine/CIsIntelligentPointerToThing.h, stlport/fable_containers.h, stlport/fable_algorithm.h.
  - One explicit instantiation of std::find_if for `list<CIntelligentPointer<const CThing> >::const_iterator` with
    CIsIntelligentPointerToThing.
  - No row-local class, no flags (find_if is `FABLE_FASTCALL` in the header), no asm, no volatile. Purity: genuine (row and test).
- **Self.** Old: the CIsHeldThing spelling. New: the CIsIntelligentPointerToThing const-iterator spelling (SELF_SYMBOLS.tsv). Catalog
  label `std::find_if` is unchanged, so relabel.tsv is header-only.
- **Bytes.**
  - vland HEAD: ns RELOCATION_MATCH; strict LEAF_MISMATCH (the short `find_if` leaf).
  - vland new: RELOCATION_MATCH in both modes.
  - Leaf: HEAD and new are both 51 bytes, Any, masked-equal, with the same relocation (+0x1A GetPItem REL32). Equal again to the copy
    0x0076CCE0's object emits (`evidence/0076d810/symcmp.txt`).
- **.drectve** equal: HEAD = new = `/DEFAULTLIB:"LIBC" /DEFAULTLIB:"OLDNAMES"`.
- **name_gate.** HEAD FAIL (9): the shared-header and local-class lines for the old local models. New PASS.
- **pk_all.** HEAD 3 EQ / 4 NOADDR. New 2 EQ / 7 NOADDR. Every addressed copy is EQ, with no NEQ and no gained reach-y copy.
  0x0041C780 drops out (the new object does not emit that pick-any copy; cause not verified, see NOTES).
- **Definer.** The new object's 10 externals are all pick-any, and its leaf is Any as at HEAD. Two are also landed selfs (0x0041C7A0,
  0x0041C7C0, both Any).
- **Definer link** (`evidence/link/`, expected counts written first):
  - HEAD: 3.
  - new: 5, the same two R-WFM2-DUP pairs again from the new row; 0 on find_if.
  - plant: 8, exactly as stated.
- **laymove** (`evidence/laymove.tsv`): 7 numeric lines, all SAME_OFFSET:
  - `_List_node<CIntelligentPointer<const CThing> >` `_M_next` 0, `_M_prev` 4, `_M_data` 8, sizeof 16;
  - CIntelligentPointer sizeof 8;
  - CIsHeldThing / CIsIntelligentPointerToThing sizeof 4;
  - `_List_iterator_base::_M_node` 0.
- **Test.** The row text (verbatim) is followed by a harness: real lists of real intelligent pointers, and GetPItem logged in order. It
  checks the hit index, front-to-back resolution, the stop at the first hit, and the empty, single and absent cases. Self-contained link,
  PASS.

## Table, census, tracker
- **TABLE_CHANGES / HAND_TABLE_CHANGES.** Header only: no reloc_bindings line is witnessed by 0x0076D810, and the old self was never a
  table line. The co-row's only relocation, GetPItem -> 0x00A01B50, is already a line under another witness. apply_table --dry: misses 0,
  multi-target 21 -> 21 (`evidence/apply_table_dry.txt`).
- **The new row's three new table pairs** are recorded by verify_and_land itself at landing:
  - find_if (new spelling) -> 0x0076D810;
  - ?GTargetingFugitiveMakeThingsEnemies@NGlobalConsole@@3_NA -> 0x0137574F;
  - ?IsEnemyOfFaction@CFaction@@QBE_NABV1@@Z -> 0x006B94C0.
  Each is the PDB / self spelling (`../../evidence/relpairs.tsv`).
- **Old-spelling census** (a self respell, so every landed emitter is checked): `CIsHeldThing` appears only in the owner's source and
  test, which the unit replaces; in rebuild/oracles/self_symbols.tsv (the line the unit replaces); and in one historic batch payload
  (2026-10-24 hand354, not a landed source). reloc_bindings 0, descriptive_names 0. Nothing else emits the old spelling.
- **Tracker** (sandbox of current HEAD, after wfr3-C0203, + this unit + the new row, against the base lwr6/post_trk after.json): 0
  NEW_SPLIT (`evidence/tracker_compare.txt`). 24 records differ. 20 are the wfr3-C0203 landing's own moves, all at addresses outside this
  unit (16 split -> agree, 2 split_unknown -> agree_std, 1 rtti -> agree_pdb, 1 spelling change). A run before that landing showed only
  the 4 below. The unit's 4:
  - 0x0076D810 agree_std -> agree_std, 1 -> 1 spelling.
  - 0x0076CCE0 agree_pdb landed n -> y.
  - 0x006B94C0 agree_pdb, spelling witness only.
  - 0x0137574F None -> agree_pdb. This new data record was not in my pre-stated list.
- **T3** (re-grepped after wfr3-C0203). No T3_PORT_QUEUE line names 0x0076D810 or 0x0076CCE0 (with or without `0x`), so T3_PULL.tsv here is
  header-only. The six lines that name the new row's relocation targets are in `../../T3_PULL.tsv`, as `pull_and_restore` (the hand354 / wfb1 form).
- **Hash-keyed lists.** datum_witnesses / einit_anchors / einit_thunks have no line for 0x0076D810 or 0x0076CCE0, so a changed row_sha1
  opens nothing. No claim names either row. One coordinator HOLDS line names the new row: `pending/2026-11-29_research/HOLDS.tsv` line 320
  (`0076cce0 wfm2 held (P1; matches at HEAD, not landed)`, the test hold). R-WFM4-1 answers it, so it closes at landing (a bookkeeping
  close: land_check stage_holds reads T3, locks and claims only) (HOLDS.tsv was rewritten at 00:26 UTC during the wfm4-ENEMY landing; at 00:27 no line names 0x0076CCE0, so the coordinator has closed it). No HOLDS line names 0x0076D810.
- **Lock.** WM4ENEMY held 0x0076D810 while editing and released it at hand-back.
