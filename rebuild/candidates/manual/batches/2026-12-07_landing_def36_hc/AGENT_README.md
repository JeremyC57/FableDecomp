# runs/hc (DEF36 scope 3): 0x0066E734 NHeroInformationScreens::CBase::CBase() onto the shared header -- READY pending ruling R36-1 (T3 nf303)

| row | old self (row-local) | new self (Ego_r.pdb + FableWin.pdb) | grade |
|---|---|---|---|
| 0x0066E734 (9 B) | ??0CBase@@QAE@XZ (global-scope `struct CBase { virtual void v00(); CBase(); }`) | ??0CBase@NHeroInformationScreens@@QAE@XZ | strict RELOCATION_MATCH PASS |

- Rename or port (R522-7): the row-local class moves into namespace NHeroInformationScreens and its one made-up virtual becomes the four
  retail virtuals (three pure), so this is a port, not an in-place respell. Source: engine/NHeroInformationScreens_CBase.h with its existing
  FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22 class (CBase(), ~CBase(), Copy, three pure virtuals, IsInventoryScreen);
  no landed row defines that macro (grep), no header change. Test: the landed trivial test, unchanged.
- The object emits ??_7CBase@NHeroInformationScreens@@6B@ (bound at 0x0123A3E0, witness 0x005B7049): vtgate2 GATE2 OK, 4 slots
  (__purecall x3 = retail 0x00BFEA08 x3, IsInventoryScreen = retail 0x004D2E41, bound). relsym 0 problems; pk_all: nothing but the leaf;
  ppcheck same; no warnings (strict and non-strict).
- TABLE_CHANGES: none. The self spelling is already bound here by 0x005CD2A6 (CTCInventoryStats ctor). Two binders outside the run still bind
  made-up spellings to 0x0066E734: ??0CInventoryListenerBase@@QAE@XZ (CTCInventoryClothing ctor) and ??0CInventoryMapListener@@QAE@XZ
  (CTCInventoryMap ctor), both in no PDB name set; they are what T3 nf303 (entry 65, "STANDIN 2") is about (NAME_FIXES.tsv).
- EXPECTED_MOVES (measured, gen/trkrun.sh): none. 0x0066E734 stays split_fixable (the two stand-in binder spellings); the tracker's self_leaf
  becomes the PDB spelling.
- land_check pre: stops at the claim check (the coordinator's); lcrest stops at holds: 0x0066E734 is column 2 of T3 nf303 (R36-1; exact line
  in evidence/NF303_LINE_exact.tsv). lcrest with REL=nf303 passes the rest (holds, results, stale, HEAD grade + pk_head):
  evidence/land_check_rest_REL_nf303.txt.
- Comment-only rewording of the row after the first grade (two identity phrases); re-graded: strict RM PASS, no warnings.
