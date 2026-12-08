# T1B6 run p62a180 (land_scripted): the six CCreatureAction_* action destructors respelt to their FableWin names on the shared headers

Answers BRIEF_T1B6 item 1 (ruling R-T1B5-1). Batch `b1` (0x0062A180 CWorld::EAControlledCreaturePlayerInteraction) lands AFTER this run.

| row | self before -> after |
|---|---|
| 0x00628F10 | `?DestVal_Music_A@@YIXPAUM@@PAX@Z` (catalog leaf; no self_symbols line) -> `??1CCreatureAction_PlayerInteractionGreet@@UAE@XZ` |
| 0x00628F30 | `?DestroyMembers@CCreatureAction_00628f30@@QAEXXZ` -> `??1CCreatureAction_PlayerInteractionInsult@@UAE@XZ` |
| 0x00628F50 | `?DestroyMembers@CCreatureAction_00628f50@@QAEXXZ` -> `??1CCreatureAction_PlayerInteractionThreaten@@UAE@XZ` |
| 0x00628F70 | `?DestroyMembers@CCreatureAction_00628f70@@QAEXXZ` -> `??1CCreatureAction_PlayerInteractionBribe@@UAE@XZ` |
| 0x00628F90 | `?DestroyMembers@CCreatureAction_00628f90@@QAEXXZ` -> `??1CCreatureAction_PlayerInteractionFlirt@@UAE@XZ` |
| 0x00628FB0 | `?DestroyMembers@CCreatureAction_00628fb0@@QAEXXZ` -> `??1CCreatureAction_TavernGameMasterInteraction@@UAE@XZ` |

- **Names (one PDB, noted):** FableWin.pdb publics `??1CCreatureAction_<Name>@@UAE@XZ`; Ego_r has no public for them. Mapping: retail 0x0062A180 builds each
  action through its ctor (0x0062DAD0 / DBC0 / DCA0 / DD80 / DE60 / DF40, each storing its class's vftable) and calls exactly one of these bodies on the
  same object after SetCurrentAction (calls at 0x0062A68D / A6B4 / A6D8 / A6FC / A720 / A40C).
- **Type records (R1):** Ego_r and FableWin both list the destructor of each of the six as `public virtual compiler-generated` and the
  `(CThingCreatureBase&, CThing*)` ctor as `public` (user-declared); copy ctor compiler-generated (`$A/tools/ctorq.py` on the llvm-pdbutil type dumps).
  So the headers declare the ctor only; the rows emit the implicit destructor.
- **Form:** each row includes its shared header (`_VIRTUAL_MODEL` + the new `_CTOR` opt-in) and a TU harness destroying a local action by name
  (the landed 0x00628EE0 `~CCreatureAction_GiveItemToThing` form; not a retail function). No local class; strict HEADER_POLICY clean.
- **0x00628F10 (separable):** the brief says it has no landed row ("bind it only"). It has one: catalog Source
  `00/62/Destval..._00628f10.cpp`, leaf `?DestVal_Music_A@@YIXPAUM@@PAX@Z` (a made-up `__fastcall` stand-in), PassPattern `OK_00628f10`, manifest
  `_global::Dtor_CCreatureActionBaseBase_00628f10`, no self_symbols line. It is ported here as the sixth row so one address keeps one name. Its line can be
  dropped from rows.txt / RESULTS / SELF_SYMBOLS / relabel / EXPECTED_MOVES to land the other five alone (then b1 still links: vland binds by the new leaf).
- **Tests:** HEAD's, unchanged (PASS_00628fX0 / OK_00628f10). No `// Flags:` (catalog /O2 /Oy /W3).

## Headers (HEADERS/, add-only; evidence/HDRCHECK2.txt default=same and =same for every existing macro; evidence/PPID.txt 21 includers, 0 differ)
Each of engine/CCreatureAction_{PlayerInteractionGreet,PlayerInteractionInsult,PlayerInteractionThreaten,PlayerInteractionBribe,PlayerInteractionFlirt,
TavernGameMasterInteraction}.h gains `FABLE_RETAIL_CCREATUREACTION_<NAME>_CTOR` (nested in `_VIRTUAL_MODEL`):
- the declaration `CCreatureAction_<Name>(CThingCreatureBase& owner, CThing* target);` (public; Ego_r + FableWin `??0...@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z`);
- `PTarget` typed as `CIntelligentPointer<CThing>` (the type the flat line's comment names; same offset +0xA8, size 8; the existing
  `unsigned char PTarget[0x8]` line kept in the `#else`). This is beyond a pure declaration: the destructor is compiler-generated in both PDBs (R1),
  so an implicit destructor over the opaque bytes would destroy nothing; with the typed member it is retail's 22 bytes. FLAGS.tsv F6-1.
- the forward declarations `class CThing; class CThingCreatureBase;` and `#include "engine/CIntelligentPointer.h"` inside the new `#ifdef`, above the
  `#pragma pack(push, 1)` (needs FABLE_RETAIL_CINTELLIGENTPOINTER from the includer).
- the two `_VIRTUAL_MODEL` static asserts pinned with FABLE_STATIC_ASSERT_AT at their old lines (30/31; Greet 31/32).
Worktree headers equal the main repo's current files.

## Table (TABLE_CHANGES.tsv): 0 adds, 0 deletes, 0 respells
No reloc_bindings line names any old spelling (`?DestroyMembers@CCreatureAction_00628f*`, `?DestVal_Music_A@...`) or any target 0x00628F10..0x00628FB0
(checked in the worktree and the main repo, 42,056 lines). No landed row calls these six bodies by name (the `??_G` rows 0x0062DB90 / DC70 / ... expand the
destructor), so there is no binder to port. The binds for the new spellings come with b1 (0x0062A180 is their caller).

## Gates (evidence/)
- Grades vland --recheck-landed: HEAD ns RELOCATION_MATCH PASS (WARN SHARED_HEADER_AVAILABLE CCreatureActionBase; STANDIN_LEAF for five);
  HEAD strict HEADER_POLICY (all six); new ns + strict (STRICT_HEADERS + STRICT_LEAF) RELOCATION_MATCH PASS x6, no WARN, no RELOC_IDENTITY.
- relsym: 6 objects, 0 problems. pk_all (pk_new_<a>.tsv): 2 NOADDR each (`??1?$CIntelligentPointer@VCThing@@@@UAE@XZ`, the harness), 0 NEQ.
- ppcheck: same (worktree v main include) for all six rows.
- Tracker (TRACKER_trkrun_p62a180.txt): exactly 6 moves (0x00628F10 agree_unverified -> agree_pdb; the five standin -> agree_pdb) = EXPECTED_MOVES.tsv.
- land_check pre stops at the claim line (expected); lcrest PASS. No T3 line names the rows. None in UNMATCHED_ROWS.tsv.
