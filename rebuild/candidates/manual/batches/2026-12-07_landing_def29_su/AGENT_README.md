# runs/su (DEF29, BRIEF_DEF29 scope 1): the CList action setters 0x0053CE97 / 0x0053CED4 and ShareData 0x0053CEAE, one unit (UNITS.tsv: 3 rows)

| row | kind | old self | new self |
|---|---|---|---|
| 0x0053CE97 SetActionOnScrollUp | port (row-local `struct CActionPointer` with `void operator=` -> engine/NUISystem_CList.h + CCountedPointer.h) | ?SetActionOnScrollUp@CList@NUISystem@@UAEXAAUCActionPointer@2@@Z | ?SetActionOnScrollUp@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z (Ego_r + FableWin) |
| 0x0053CED4 SetActionOnScrollDown | port (same) | ?SetActionOnScrollDown@CList@NUISystem@@UAEXAAUCActionPointer@2@@Z | ?SetActionOnScrollDown@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z (Ego_r + FableWin) |
| 0x0053CEAE CCountedPointer<CAction>::ShareData | port (row-local `struct CCPtr` stand-in -> engine/CCountedPointer.h, existing FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA) | ?ShareData@CCPtr@@QAEXPAXPAJ@Z | ?ShareData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXPAVCAction@NUISystem@@PAVCCPPointerInfo@@@Z (Ego_r + FableWin) |

## R28-1 resolved without touching CCountedPointer.h
DEF28 found VC7.1 /Os never expands the PDB-spelled `CCountedPointer& operator=` into an out-of-line setter (tail `jmp ??4`); retail did.
The cause is where the setters are defined, not the operator= body: **the setters are in-class inline members of the original CList
header.** Evidence (two PDBs + retail placement):
- Ego_r.pdb `release\ui_list.obj` module stream: indices 72-90 are the deferred inline block (GetSelectedChild, GetAlphaOffset,
  SetLastInputTimeToBeNow, ..., SetRecomputeOffsets, CCountedPointer<CAction>::ShareData 87, GetPositionOffset 88,
  SetActionOnScrollUp 89, SetActionOnScrollDown 90), after every out-of-line CList function (ScrollToLastChild is index 20).
- FableWin.pdb `debug\ui_list.obj`: indices 2-19 follow CList::CList (1) in the class's declaration order (GetSelectedChild,
  GetPositionOffset, ..., SetActionOnScrollUp 8, SetActionOnScrollDown 9, SetDefaultChild 10, ... SetRecomputeOffsets 19), then ??_G 20:
  the inline virtuals the constructor's vftable references.
- Retail keeps them in the ui_list COMDAT tail (0x0053CDC3 .. 0x0053CED4), ShareData 0x0053CEAE between the two setters.

Trial compiles (x/d, scratch; mnemonics only): the same `CCountedPointer& operator=` (template or not) is expanded into a setter that VC7.1
compiles as a deferred inline function (in-class body, or out-of-class `inline`, emitted through the vftable) and tail-jumped from an
out-of-line one; `void operator=` expands in both (HEAD's row-local model). No body, pragma placement, /O1 /Os /Ob1 /Ob2 or inline_depth
variant of the out-of-line form expands it; only `__forceinline` does (not used).

So the opt-in is in engine/NUISystem_CList.h (DEF set since DEF25; not in BRIEF_BEH35's set):
`FABLE_RETAIL_CLIST_INLINE_ACTION_SETTERS` defines the two setters in class (`{ CPActionOnScrollUp = action; }`), same declarations and
access, the old declarations kept under `#else`. engine/CCountedPointer.h is not changed: the PDB `CCountedPointer& operator=` stays as is.

## TU
The rows are the CList(long) constructor TU (the landed ??_G 0x0053CFA6 / CFrontEndList 0x0054DA60 pattern) plus the opt-in: the
constructor needs the vftables, the vftables reference the inline setters, so VC7.1 emits SetActionOnScrollUp, ShareData,
SetActionOnScrollDown in retail's order. cmpfn (evidence/CMPFN.txt): all three instruction-equal to retail.

## Checks (evidence/)
- Strict headers + strict leaf RELOCATION_MATCH PASS x3, no warning (grade_new_st); non-strict same (grade_new_ns); HEAD strict =
  HEADER_POLICY / LEAF_MISMATCH (grade_head_st).
- pk_all v HEAD (with /Gr): 0 NEQ in all three (PK.txt). relsym: 0 problems. vtgate: 3 vftables x 3 objects, UNBOUND=0.
- MIVT by hand (MIVT.txt): before, CONFLICT at slots 154 / 155 / 160; after this run's tables + the two derived slot lines, only 160
  (RestoreState, held).
- hdrcheck2 (HDRCHECK2.txt): default=same and every pre-existing macro =same; transitive includer preprocess compare 188 rows (src +
  tests) 0 differing (INCLUDERS_PP.txt). ppcheck same x3 (PPCHECK.txt). The header base equals /home/user/FableDecomp's.
- Census (CENSUS.txt): of the 16 landed sources spelling CActionPointer, only 0x0053CE97 / 0x0053CED4 reference the made-up
  ?ShareData@CActionPointer@NUISystem@@... binder: TABLE_CHANGES deletes it.
- EXPECTED_MOVES (MOVES.txt): 3 moves, identical with the two derived slot lines applied.

## Landing notes
- FLAGS.tsv: /Gr x3 (R27-1, as def28_cc): set build_candidates.ps1 CompilerFlags after `pre` (which runs on the catalog flags), before land.
- HAND_TABLE_CHANGES_DERIVED_expected.tsv is informational (the slot reader derives the two setter lines from ~CList / the cc TUs).
- No relabel (catalog names already right). Tests: HEAD's (unchanged, PASS).
- FLAGS measured on these objects: catalog flags = same leaf grades, pk 1 NEQ (the vector copy 30 v 35, evidence/PK_catalogflags.txt); /Gr = 0 NEQ.
- RULINGS_NEEDED R29-1 (non-blocking): the opt-in adds inline bodies in NUISystem_CList.h instead of an operator= body change in CCountedPointer.h.
