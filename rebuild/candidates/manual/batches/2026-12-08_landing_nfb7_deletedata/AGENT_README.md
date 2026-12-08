# deletedata (NFB7, PRIORITY nfb7) -- three made-up `OnDie` selves are PDB-proven CCountedPointer<T>::DeleteData; their binders and callees

No B address is touched (none of the 7 rows, nor 0x007A0770 / 0x009F9020, is in UNMATCHED_ROWS.tsv). FABLE_ROOT wt_BEH69 at 06cb20ecd1;
every orig/ file equals the main checkout's current file.

| address | old self | new self | role |
|---|---|---|---|
| 007f3f00 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` | `?DeleteData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@SIXPAX@Z` | DeleteData (Ego_r 0x007ED1C0 + FableWin 0x027B1310) |
| 007a4120 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` | `?DeleteData@?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@SIXPAX@Z` | DeleteData (Ego_r 0x007A93A0 + FableWin 0x026B9600) |
| 009a73b0 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` | `?DeleteData@?$CCountedPointer@VCProfileManager@@@@SIXPAX@Z` | DeleteData (Ego_r 0x00AF4B90 + FableWin 0x02F8E660) |
| 009a7510 | made-up `?Reset@CCountedPointer_009a73b0@@QAEXPAX@Z` | `?Reset@?$CCountedPointer@VCProfileManager@@@@QAEXPAVCProfileManager@@@Z` | the binder of 0x009A73B0 (Ego_r 0x00AF4C90 + FableWin 0x02F8DEE0) |
| 009a6610 | unchanged | unchanged | the caller of 0x009A7510: its CPProfile stand-in wrapper dropped |
| 007f2360 | `??1CLightningBranch@@QAE@XZ` (unscoped, row-local class) | `??1CLightningBranch@CTCLightningNode@@QAE@XZ` | the callee of 0x007F3F00 (Ego_r 0x007EB810 + FableWin 0x027AE830) |
| 007f2dc0 | unchanged | unchanged | a definer of the newly bound `??1CLightningBranch@CTCLightningNode@@QAE@XZ` (one define, see below) |

## Identity and ICF (evidence/CALLERS.txt)
- Each DeleteData is referenced in retail only as the count block's DeleteFunc immediate (`mov dword ptr [eax+4], imm`): 0x007F3F00 at 0x007F3F86
  (CCountedPointer<CLightningBranch>(T*) 0x007F3F60), 0x007A4120 at 0x007A4236 (CCountedPointer<CLightningBeam>(T*) 0x007A4210) and 0x007A18FC
  (MakeRandomBeam), 0x009A73B0 at 0x009A7560 (inside Reset 0x009A7510, called once, 0x009A69A3 in CSystemManager::Initialise after `new` 0x78 +
  ctor 0x009F9160 for member +0xF8 = Ego_r CSystemManager::ProfileManager `CCountedPointer<CProfileManager>`).
- **No ICF fold**: each PDB has one name per address; each body calls a different destructor (0x007F2360 / 0x007A0770 / 0x009F9020), and each
  destructor has exactly two retail callers: its scalar deleting destructor and this DeleteData. A fold needs equal relocation targets.
- 0x009F9020 = `??1CProfileManager@@QAE@XZ` (landed under that spelling; reloc_audit's stale label `CNavigableTextUIManager_Destructor` is only a
  label): it destroys +0x68 / +0x50 / +0x5C / +0x4C = Ego_r CProfileManager ProfileTree / IDToProfileName / ProfileNameToID / ProfileList at STLport
  sizes (list 4, map 12; ProfileList +0x4C as in Ego_r; sizeof 0x78 = the `new`).

## Port
- The three DeleteData rows: the shared `CCountedPointer<T>::DeleteData` body, explicit instantiation of the member alone (the 0x00443500 /
  0x006BAA70 form). T's destructor must be out of line so `delete` calls it:
  - engine/CTCLightningNode.h: new add-only opt-in `FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL` (`~CLightningBranch();` in the FRAMEUPDATE nested class);
  - engine/CTCWillLightning.h: new add-only opt-in `FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL` (`~CLightningBeam();`);
  - CProfileManager has no shared header (0x009A6610 declares it locally too): declared in 0x009A73B0 / 0x009A7510 with its destructor only.
- 0x009A7510: the 0x0069C3D0 recipe (`template void CCountedPointer<CProfileManager>::Reset(CProfileManager*);`); its pick-any DeleteData COMDAT
  is pk EQ at 0x009A73B0. HEAD test kept (standalone model; pass pattern unchanged).
- 0x009A6610: `struct CPProfile` deleted; member +0xF8 is `CCountedPointer<CProfileManager>`, whose Reset the row already declares only
  (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL, as its six FAM10 siblings). CPSound (0x009A72D0) is left as it was (T not proven here).
- 0x007F2360: was a row-local top-level `struct CLightningBranch`; now the header's nested class (members PTarget / PEffect, the header's
  descriptive names) with the DTOR_DECL opt-in. HEAD test kept.
- 0x007F2DC0: one `#define FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL`. Without it, once 0x007F2360 carries the nested spelling, this object's
  implicit inline `~CLightningBranch` COMDAT is a new NEQ at 0x007F2360 (measured: evidence of the census + pk in the after root). With it, no copy is
  emitted and its DeleteData COMDAT becomes EQ at 0x007F3F00 (was NEQ). The leaf stays RELOCATION_MATCH PASS strict.

## Gates (evidence/)
- GRADE: HEAD (runwork) strict LEAF_MISMATCH x4 (OnDie / Reset stand-ins), 0x009A6610 HEADER_POLICY; new: **RELOCATION_MATCH PASS strict + non-strict for
  6 rows**, 0x009A6610 RELOCATION_MATCH PASS non-strict and strict HEADER_POLICY at HEAD and after alike (pre-existing row-local classes; the
  R-NFB1-2 / R-NFB3-1 precedent: no new debt). GRADE_after_* (sandbox root carrying this run's selves, table and relabel): the same, and the HEAD
  RELOC_NAME warnings (`_helper_9f9020`, `?Destroy_009a73b0@@`) are gone.
- RELSYM: 2 problems, both 0x007F2DC0's `??$sort@...CParticleUpdate...` UNDEFs, identical at HEAD (not this run's).
- pk (pk_new_*, PK_AFTER.txt with the after tables): no new NEQ in any object. Gained only NOADDR pick-any `??_G<T>` COMDATs (the scalar deleting
  destructor `delete` instantiates; the F-NFB5-2 pattern), and in 0x009A7510 `??0CCPPointerInfo`, `ReleaseData<CProfileManager>` (NOADDR) and
  DeleteData<CProfileManager> (EQ at 0x009A73B0). 0x007F2DC0: NEQ 5 -> 4 (DeleteData now EQ); its other 4 NEQ are HEAD's.
- CENSUS_deletedata.txt: 314 landed sources compiled, 0 CLFAIL. Each deleted spelling is referenced only by the row that drops it. The new spellings:
  `??1CLightningBeam@CTCWillLightning@@QAE@XZ` is already 0x007A0770's self (also defined by 0x007A4210 / 0x007A0D90 at HEAD: unchanged);
  `??1CProfileManager@@QAE@XZ` is 0x009F9020's self; `??1CLightningBranch@CTCLightningNode@@QAE@XZ` was defined only by 0x007F2DC0 (fixed above).
- PPCHECK 10 same / 0 DIFF; PPID_includers.txt: all 26 transitive includers of the two headers preprocess identically with the run headers swapped
  into a full include-tree copy (positive control: the two rows DIFF); HDRCHECK2: both CHANGED, default and every existing macro `=same`; no
  `FABLE_STATIC_ASSERT_AT` line pin moved (pins are explicit). VTGATE2 / vtmi GATE2 OK (new + HEAD); PURITY genuine/genuine x7.
- TRACKER_deletedata.txt: 7 moves (EXPECTED_MOVES.tsv). land_check pre stops at the claim (coordinator's); lcrest **PASS**.

## Tables
- SELF_SYMBOLS.tsv: 007f3f00, 007a4120, 009a73b0, 009a7510, 007f2360. relabel.tsv: the same five.
- TABLE_CHANGES.tsv, **reloc_bindings lines deleted (5), none respelt or added**:
  `@Mapwho_Member@4 007a0770 007a4120`, `@Mapwho_Cleanup@4 007f2360 007f3f00`, `_helper_9f9020 009f9020 009a73b0`,
  `?Destroy_009a73b0@@YIXPAX@Z 009a73b0 009a7510`, `?Reset@CPProfile@@QAEXPAVCProfileManager@@@Z 009a7510 009a6610`.
- Kept, now equal to their target's own self: `?DeleteData@?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@SIXPAX@Z 007a4120 007a4210`,
  `?DeleteData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@SIXPAX@Z 007f3f00 007f3f60` (the crc precedent; deletable if the coordinator prefers).

## Not done here (NAME_FIXES.tsv / DEBT.tsv)
- 0x007F3F60 and 0x007A4210 / 0x007A0D90 instantiate DeleteData with the destructor inline (NEQ COMDATs at HEAD, unchanged by this run): each could
  define the new DTOR_DECL macro. 0x009A72D0 (CPSound) keeps its stand-in.
