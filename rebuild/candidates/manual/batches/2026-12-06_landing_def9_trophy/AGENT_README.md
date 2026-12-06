# runs/trophy (agent DEF9, 2026-12-06): the 0x006DD980 SheatheTrophy port (PRIORITY def11, DEF8 ruling 3) with its Clone and ??_G

land_scripted run dir, 3 rows (one Option S unit), worktree wt_DEF9 0078ee824e. HEADERS/ carries one overlay header.

| row | new self | form |
|---|---|---|
| 006dd980 | ?FinishAction@CCreatureAction_ShowToSheatheTrophy@@UAEXXZ (Ego_r / FableWin; tracker agree_pdb at HEAD already) | owner |
| 006dfce0 | ?Clone@CCreatureAction_SheatheTrophy@@UBEPAVCCreatureActionBase@@XZ (Ego_r + FableWin) | thin, includes the owner |
| 006df9b0 | ??_GCCreatureAction_SheatheTrophy@@UAEPAXI@Z (Ego_d, one PDB; FableWin ??_E alias) | thin, includes the owner |

- **Port (R522-7):** the owner's row-local CCreatureActionBase / CCountedPointer / CIntelligentPointer / SheatheItemToInventory / ShowTrophy
  models and the made-up `v00` virtual are gone: shared headers with existing opt-ins (CCreatureActionBase PCREATURE, SheatheItemToInventory R1
  IMPLICIT_DTOR, ShowTrophy USE) plus ONE new add-only opt-in on the granted engine/CCreatureAction_SheatheItemToInventory.h:
  FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_COPYCTOR_DECL (declares the copy ctor, out of line in retail at 0x006A0C50, landed).
  Without it Clone inlines the copy (83 v 47 bytes) and the TU gains NEQ copies (??0CCreatureActionBase(const&) 0x0062EBC0,
  ??_GCBaseIntelligentPointer 0x00A01C50, ??_G CIntelligentPointer<CThingCreatureBase> 0x004D6915, the 0x006A0C50 copy): RULINGS_NEEDED 1
  (R1: whether FableWin marks this copy ctor compiler-generated was not re-read; the bytes need the declaration, R1's "if possible" clause).
  CCreatureAction_SheatheTrophy and CCreatureAction_ShowToSheatheTrophy have no engine header: declared in the owner (no-header precedent),
  SheatheTrophy overriding slot 0 and slot 11 (Clone) only, as retail vftable 0x0125FB14 v 0x0125C83C shows.
- **Header proof:** hdrcheck2 CHANGED engine/CCreatureAction_SheatheItemToInventory.h, default and every existing macro =same (the single-macro
  pass of the new macro is cpp-err, as for IMPLICIT_DTOR: the header #errors without FABLE_RETAIL_CCREATUREACTIONBASE); gen/ppincluders.sh: 20
  landed includers preprocess identically with / without the overlay.
- **Grades (evidence/):** HEAD strict SHARED_HEADER_AVAILABLE / HEADER_POLICY -> new RELOCATION_MATCH PASS strict x3 (byte-identical but
  relocations; WARN STANDIN_LEAF on 006df9b0 is the worktree catalog spelling, fixed by relabel.tsv). Tests: HEAD's.
- **Checks:** pk_all 0 NEQ HEAD / new on all three (no gained copy); relsym 0 problems; vtgate 1 vftable per object, 70 slots, 0 unbound (the
  v00 slot is gone).
- **T3:** 0x006DF9B0 is named by T3 route4-identity: this run is its identity fix (release at landing).
- **Grade overlay note:** the thin rows include `../src/compiled/00/6d/<owner>`; for grading, $A/src/compiled/00/6d/ holds a copy of
  rows/006dd980.cpp (cmp same). Landing replaces the owner first.
