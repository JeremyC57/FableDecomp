# BEH68 run uHB (land_scripted, PRIORITY beh68 RN67-4): new shared engine/NCreatureMode_CModeHoverBase.h; the five CModeHoverBase rows re-ported onto it; 0x008EC050 respelt to ??_G
Lands AFTER uMB (0x00739E20 pick-any): without it this run adds 6 LNK2005 pairs on ??1CModeBase (logs/LINK_census.txt, POST_uHB_without_uMB).
| row | old self | new self | form |
|---|---|---|---|
| 0x00743D40 | ??1CModeHoverBase@NCreatureMode@@UAE@XZ | unchanged | **RN67-1 resolved: no scaffolding.** A thin row `#include` of 0x00744040: with the header's implicit destructor, that TU emits ~CModeHoverBase as a pick-any COMDAT (its ??_GCModeHoverNormal calls it), symeq dd62ea5a43f6 = the 111-byte retail copy. FableWin puts ??1CModeHoverBase (0x024C06C0) in tc_creature_mode_manager.obj beside ??_GCModeHoverNormal and the ctor. Both scaffolding helpers (NF542 emitter + define-first use) are gone. (An intermediate form, BEH67's model moved to the header with the helpers kept, gave an object section-identical to HEAD's, 29 / 29.) |
| 0x00744040 | ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z | unchanged | the header (implicit ~CModeHoverBase, R1) in place of the user-declared `virtual ~CModeHoverBase();` + opaque pad; 0x00743D40's macro set added (CMODEBASE_INLINE_DTOR, DRAGONBASE_LIFETIME_PASS29, STLP_LIST_CLEAR_OUTOFLINE) |
| 0x00744160 | ?Alloc@CModeWalkInAllDirections@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z | unchanged | as 0x00744040 (+ CANIMFILTEROFGROUP_INLINE_CTOR) |
| 0x008EAC40 | ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z | unchanged | port: the row-local CModeBase(CThing*) stand-in, CHoverStateVector / CHoverAnimList / SHoverAnimNode models and the local CCharString go; the ctor is `CModeHoverBase(CThing& thing) : CModeBase(thing) { CurrentName = ""; }` on the header (STLport vector / list from the shared containers; FABLE_RETAIL_CMODEBASE_CTOR). Byte probe 99 / 99 at the first try |
| 0x008EC050 | ?CModeHoverBase_scalar_deleting_destructor@@YIPAXPAUCModeHoverBase@@HI@Z (made-up free stand-in) | ??_GCModeHoverBase@NCreatureMode@@UAEPAXI@Z (FableWin, one PDB; Ego_r has the ??_E) | thin row `#include` of 0x008EAC40 (the 0x00744130 form); relabel.tsv (`scalar deleting destructor') |
| 0x00744130 / 0x007441A0 | ??_GCModeHoverNormal / ??_GCModeWalkInAllDirections | unchanged | thin rows, source unchanged; re-graded because their owners change |
- Why the macro set in 0x00744040 / 0x00744160: with the implicit destructor, both objects now emit ~CModeHoverBase as a pick-any COMDAT (retail 0x00743D40). Without
  CMODEBASE_INLINE_DTOR it calls ??1CModeBase (96 bytes); without DRAGONBASE_LIFETIME_PASS29 the WeaponBasedFilter's destructor is not inlined. With 0x00743D40's set the copy is
  symeq dd62ea5a43f6 = the 111-byte retail copy (evidence/SYMEQ.txt), and ??_GCModeHoverNormal / ??_GCModeWalkInAllDirections still call it (40 / 37 bytes EQ).
## Header (HEADERS/engine/NCreatureMode_CModeHoverBase.h, NEW; hdrcheck2: `NEW engine/NCreatureMode_CModeHoverBase.h`)
- NCreatureMode::CModeHoverBase : CTCCreatureModeManager::CModeBase, Ego_r members at retail offsets, nested CRadialArea / CHoverState, CHoverAnim declared; no user-declared
  destructor (R1: `public virtual compiler-generated` in Ego_r + FableWin); the ctor, the 4 CModeBase overrides, 2 protected pures, 2 protected virtuals (slots 12..15). sizeof 0x40 asserted.
- No existing includer. Strict grading's SHARED_HEADER_AVAILABLE keys on engine/<Class>.h (verify_and_land.shared_header_redefinitions; only NPlayerGui_ has a prefix
  rule), so the ~20 other landed rows that declare CModeHoverBase row-locally (0x008EA500 .. 0x008EC1A0, 0x00743DD0 / 0x00743DF0 / 0x00743E20 / 0x007440D0 / 0x00744250 ...) are not
  flagged by this header; their move onto it is follow-up debt (DEBT.tsv).
## Gates
- vland --recheck-landed, strict headers + strict leaf, overlay HEADERS, on a symlink shadow root holding the three ported owners (the thin rows include them):
  7 / 7 RELOCATION_MATCH + PASS, no WARN, relabelled oracle for 0x008EC050 (logs/vland_s1.log). Tests: HEAD's (all 7 unchanged).
- pk_all against main HEAD: EQ 9 / 9 / 5 / 6 / 7 / 9 / 5, NEQ 0 each. The only EQ_AMBIG is ??_GCAnimFilterBase (EQ 0x00834CD0, NEQ 0x00429A45): symeq 2bac4ed7ec7e in every
  object = HEAD's landed 0x00744040 / 0x00744160 objects (RN67-2 waiver form). Gained pick-any copies at table addresses: ??1CModeHoverBase 0x00743D40 EQ, ??1CAnimFilterOfGroup
  0x00739DB0 EQ, ??0CIntelligentPointer<CThing> EQ_AMBIG EQ. ??1CModeBase is NOADDR (0x00739E20 is split_fixable); its copy is symeq uMB's.
- vtgate2 (VTG_EXTRA): ??_7CModeHoverBase 16 / 16 OK (slots 12 / 13 _purecall), ??_7CModeHoverNormal / ??_7CModeWalkInAllDirections OK, ??_7CModeBase 12 / 12 OK. The BAD lines
  are only the ??_ECAnimFilterBase / ??_ECAnimFilterNoGroup notes of the waived copy (HEAD's objects carry them).
- s_unit_check --objdir (shadow with all 7 rows): units 0x00744040 + 0x00743D40 + 0x00744130, 0x00744160 + 0x007441A0, 0x008EAC40 + 0x008EC050 OK (DEF checked); the 3 FAILs are HEAD's.
- Link census (logs/LINK_census.txt; the 50 landed sources defining CMODEBASE_INLINE_DTOR or naming the hover classes, VC7.1 link): HEAD 7 LNK2005; after uMB 4; after uMB + uHB 6:
  the two added are the RN66-4 Option S owner pairs of the two new thin members (??0CModeHoverNormal: 0x00743D40 against its owner 0x00744040; ??0CModeHoverBase: 0x008EC050
  against 0x008EAC40). uHB without uMB: 15. New unresolved symbols after uMB + uHB: _free /
  __purecall / _malloc and the bound ?clear@?$_List_base@...CHoverAnim... (0x00742290); ?v00@CModeHoverBase (HEAD's stand-in) is gone (evidence/LINK_new_unresolved_vs_uMB.txt).
- land_check pre (no-claim, overlay): PASS. wsweep: 0 missing (21 witnessed). Witness sim: 21 / 21 table lines reproduced (leaf 6, slot 15).
- Tracker: 0x008EC050 agree_unverified -> agree_pdb. The other six stay agree_pdb.
## Table lines
- TABLE_CHANGES: none. No reloc_bindings line names the old 0x008EC050 self or HEAD 0x008EAC40's stand-ins (??0CModeBase@@QAE@PAVCThing@@@Z stays: it is 0x0073EAC0's own
  made-up self, witnessed by 0x0073FDB0; not this run's). Nothing deleted or respelt.
- DERIVED: the witness derive proposes only ??_E slot-0 lines (not landed); DERIVED_TABLE_CHANGES_proposed.tsv is header-only.
- T3_PORT_QUEUE: no line names these 7 rows.
