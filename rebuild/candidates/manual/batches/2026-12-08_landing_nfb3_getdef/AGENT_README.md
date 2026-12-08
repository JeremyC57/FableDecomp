# getdef (NFB3, acctB_b12b6) -- 0x006B9D90 is CDefinitionManager::GetDef<CFactionDef>(long, CDefPointer<const CFactionDef>*) const

Prerequisite for B's 0x006B97E0 draft (CFactionManager ctor, not landed, B's): after this run the spelling its two GetDef calls need,
`??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z`, is 0x006B9D90's self, so B's object binds it
with no table line. No B address is touched; 0x006B97E0's catalog label stays B's.

| address | old | new |
|---|---|---|
| 006b9d90 (self) | made-up `?GetDef_006b9d90@CDefinitionManager@@QAE_NJAAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z` (local model) | `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z` (shared headers) |
| 007713c0 (caller, self unchanged `?SetupFromDef@CTCOpinionSource@@QAE_NJ@Z`) | calls `??$GetDef@$$CBVCFactionDef@@@CGameDefinitionManager@@QBE_NJAAV...` and defines a same-TU stand-in body of it | calls (UNDEF) the new 0x006B9D90 spelling; no stand-in body for it |

## Name evidence
- **FableWin.pdb 0x01F3D3A0** `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z`. Ego_r.pdb and
  Ego_d (egod_pdb_names / egod_carved_names) have no GetDef<CFactionDef>: **one PDB set**, used as proven, noted (no descriptive line).
- The form (CDefinitionManager member template, QBE, pointer out parameter) is what Ego_r gives for its 7 GetDef<T> instances (e.g. 0x0075F5C0
  GetDef<CThingPhysicalSwitchDef>, the label 0x007713C0's comment cites) and what engine/CDefinitionManager.h line 116 declares; no PDB set has
  any `CGameDefinitionManager::GetDef` (the header's own comment at line 42 says so).
- Type: Ego_r.pdb CTCOpinionSource +36 `CDefPointer<CFactionDef const> RestrictToFactionAndAllies`, the out pointer 0x007713C0 passes.
- Retail callers (CALLERS.txt): 0x006B9883 (inside B's 0x006B97E0) and 0x00771453 (inside 0x007713C0). Nothing else.

## Port
- 0x006B9D90: the landed GetDef<CRegionDef> 0x006BD060 form token for token (engine/CFactionDef.h + engine/CDefinitionManager.h,
  GETDEF_GLOBAL_BODY + SETDYNAMICCAST_REREAD, one explicit instantiation). Test = 0x006BD060's test on CFactionDef (+ a `CCharString::~CCharString`
  stub for CFactionDef's two vector<CCharString> members); prints `006b9d90_TEST PASS 48 ...` (pass pattern `006b9d90_TEST PASS` unchanged).
- 0x007713C0: minimal respell of the existing local model (as 0x00768120 did for GetDef<CThingBaseDef>, but without its full shared-header
  port): a local `class CDefinitionManager` declaring `template <class T> bool GetDef(long, CDefPointer<const T>*) const;`, the local
  CGameDefinitionManager derives from it (`using CDefinitionManager::GetDef;`), the call passes `&RestrictToFactionAndAllies`, and the same-TU
  stand-in body of the faction instance is deleted (with the real spelling it would be a fake pick-any copy of 0x006B9D90's COMDAT). The
  COpinionSourceDef call (0x007719C0, `CDefSlot` form) is untouched (see "Other instances"). The row comment's "PDB ...AAE_NJ@Z" is corrected
  to QAE (Ego_r 0x005A5D20 + FableWin 0x01F3B340 both public; the self was already QAE). Test: the HEAD test with the same model change; its
  stand-in body moved into the stubs (unchanged behaviour; the rest of its verbatim copy predates naming wave 18 / NF48, as at HEAD).
- Flags unchanged (catalog default for both). No header change, no HEADERS/.

## Gates (evidence/)
- GRADE_head_*: 0x006B9D90 RELOCATION_MATCH PASS (STANDIN_LEAF warn) / strict HEADER_POLICY; 0x007713C0 RELOCATION_MATCH PASS / strict HEADER_POLICY.
- GRADE_new_* (worktree tables) and GRADE_after_* (sandbox with this run's self + table delete): 0x006B9D90 **RELOCATION_MATCH PASS strict and
  non-strict**; 0x007713C0 RELOCATION_MATCH PASS non-strict, strict HEADER_POLICY as HEAD. No RELOC_NAME / RELOC_CONFLICT / other warning.
  Strict SHARED_HEADER_AVAILABLE set of 0x007713C0: HEAD's 8 classes + **CDefinitionManager** (the new local base): R-NFB3-1.
- SYMS_GetDef.txt: the new 0x007713C0 object's UNDEF is byte-for-byte the 0x006B9D90 Leaf; the old CGameDefinitionManager faction COMDAT is
  gone; the 0x006B9D90 object defines exactly the new spelling.
- GATES.txt / RELSYM*.txt: pk new v HEAD: 0x007713C0 NEQ 2 -> 1 (the deleted fake faction body was NEQ at 0x006B9D90; the remaining NEQ is the
  pre-existing 0x007719C0 CDefSlot stand-in body); 0x006B9D90 7 NOADDR (header inline helpers), no NEQ. relsym: 3 -> 2 problems (FindDef_s7r_1
  gone; FindDef_s7r_0 / ReleaseDef_s7 pre-existing). PK_AFTER.txt (sandbox tables): 0x006B9D90 SELF, no NEQ; 0x007713C0 only the old 0x007719C0
  NEQ. PK_MAIN (main checkout's tables): same counts.
- CENSUS_getdef.txt: the 28 landed sources naming CFactionDef or including engine/CTCOpinionSource.h, compiled by the catalog route, 0 CLFAIL:
  nobody defines or references the new spelling or the old self; only 0x007713C0 defines the old CGameDefinitionManager spelling (positive
  control; removed by this run). No `#include "../src/compiled/..."` includer of either source.
- PURITY.txt genuine / genuine. PPCHECK 4 same / 0 DIFF (worktree v main include). VTGATE2 OK. orig/ = main's current files (4 / 4).
- TRACKER_getdef.txt: exactly 1 move, 0x006B9D90 split_unknown -> agree_pdb (EXPECTED_MOVES.tsv). 0x007713C0 stays split_fixable (its other
  spelling is binder 0x00771510's stand-in, T3 nf289 entry 60).
- land_check pre: stops at the claim (coordinator's). lcrest: **holds 0x007713C0 on T3 nf289 entry 60** (binder 0x00771510's stand-in
  `?SetupFromDef@CStateStackOwner_00771510@@QAEXPAUCStateDef@@@Z`, not this run's port): R-NFB3-2.
  Check, not a release: lcrest re-run past that hold (REL=nf289) passes every remaining stage (holds, results, stale, HEAD graded +
  pk_head): evidence/land_check_rest_past_nf289.txt. The real verdict stays evidence/land_check_rest.txt (held).

## Tables
- TABLE_CHANGES.tsv: 1 delete -- `??$GetDef@$$CBVCFactionDef@@@CGameDefinitionManager@@QBE_NJAAV?$CDefPointer@$$CBVCFactionDef@@@@@Z 006b9d90 007713c0`.
  No add (the new call resolves through 0x006B9D90's new self).
- SELF_SYMBOLS.tsv: 006b9d90. relabel.tsv: empty (the catalog / manifest label `CDefinitionManager::GetDef<CFactionDef>` is already right).

## Other instances (listed, not widened)
- Same wrong class / reference form in reloc_bindings: `??$GetDef@$$CBVCOpinionSourceDef@@@CGameDefinitionManager@@QBE_NJAAU?$CDefSlot@...@@@Z
  007719c0 007713c0` (FableWin 0x01F3D2F0 `??$GetDef@VCOpinionSourceDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCOpinionSourceDef@@@@@Z`)
  and `??$GetDef@$$CBVCCameraModeDef@@@CGameDefinitionManager@@QAE_NJAAV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z 0056d0c0 0069a1a0`.
  Other non-retail GetDef bindings: `...CDefinitionManager_Calls@@...` 007c3a60 (w 007c3040); the QAE (non-const) forms 004aba00 (w 0049f2d0,
  a reference to a raw pointer), 0043ffa0 (w 00665510), 0044ba90 (w 00449d90).
- 71 other landed GetDef<T> rows (72 before this run) still have made-up `?GetDef_<addr>@CDefinitionManager@@QAE_N...AAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z` selves
  (self_symbols; e.g. 0x007719C0, 0x0056D0C0); each can take this run's 0x006B9D90 port. NAME_FIXES.tsv lists the two above whose binding names
  the def type: 0x007719C0 (FableWin 0x01F3D2F0) and 0x0056D0C0 (binding says CCameraModeDef; FableWin 0x0220B7B0 has that long-index form).
