# runs/uAF (agent BEH43, 2026-12-07): the CAnimFilterOfGroup selves 0x0073E940 / 0x0073E9A0 to their PDB spellings (landing beh42 ruling 5) -- READY

| address | change | grade |
|---|---|---|
| 0x0073E940 | port + respell `?Accepts@CAnimFilterOfGroup@@UAEJABUCAnimInfo@@@Z` (made-up name, long return, non-const, row-local CAnimInfo / class / CDefStringTable models) -> `??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z` (Ego_r 0x005269B0 + FableWin 0x01DD3490; vftable 0x01267568 slot 0) on engine/CAnimFilterOfGroup.h + engine/CAnimationEntry.h; `entry.GroupName.GetCRC() == GroupCRC` (CDefString::GetCRC, Ego_r / FableWin `?GetCRC@CDefString@@QBEKXZ`, inline as retail). The bool compare emits the retail `sub ; neg ; sbb ; inc` (HEAD's "needs a long" comment was wrong). relabel.tsv: catalog name `Accepts` -> `operator()` (vland STANDIN_LEAF otherwise) | RELOCATION_MATCH PASS strict, first attempt |
| 0x0073E9A0 | port + respell `?Clone@CAnimFilterOfGroup@@UAEPAV1@XZ` (non-const, covariant) -> `?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ` (Ego_r 0x00526A10 + FableWin 0x01DD34C0; slot 1) on the header's `_CTOR` opt-in (out-of-line `??0CAnimFilterOfGroup@@QAE@ABVCCharString@@@Z` 0x0073E8F0, existing binder line) | RELOCATION_MATCH PASS strict, first attempt |

- Why: every object that emits `??_7CAnimFilterOfGroup@@6B@` from engine/CAnimFilterOfGroup.h (the landed 0x008AC3F0 / 0x008CC0B0 ctors, runs/uMS2)
  read vtgate2 BAD on slots 0 / 1 against the made-up selves (landing beh42 ruling 4's listed debt). After this run both slots read OK.
- CDefString::GetCRC: the header's inline body sits under `FABLE_RETAIL_CDEFSTRING_TRANSFER` (declaration-only TransferBinaryIn) +
  `FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29` (gates only that line in CDefString.h; CDefinitionManager.h / fable_definition_table.h are not
  included). No header edit.
- DESCRIPTIVE_REMOVE.tsv: the descriptive_names.tsv line of 0x0073E940 (the old made-up spelling); remove it at landing.
- TABLE_CHANGES: none (no binder line names any of the four spellings; grep of rebuild/src: only the two run rows used the old ones; the 105 other
  rows with a row-local CAnimFilterOfGroup use placeholder slots and emit neither).
- Tests: HEAD's tests modelled the class under its own name (`class CAnimFilterOfGroup`, the nf425 test rule); replaced by standalone models
  (`GroupFilterModel`) with the same registered pass lines (`0073e940_TEST PASS`, `0073e9a0_TEST PASS`).
- Gates: strict headers + strict leaf 2/2 RELOCATION_MATCH PASS (logs/vland_s2.log, with relabel); pk_all NEQ=0 (EQ=0, NOADDR 1 / 0); vtgate2 GATE2
  OK 2/2; relocation symbols: `?GDefStringTable@@3VCDefStringTable@@A` and `??2@YAPAXI@Z` existing lines; trksim2 0x0073E940 agree_descriptive ->
  agree_pdb, 0x0073E9A0 rtti_identified -> agree_pdb; land_check pre (no-claim) PASS; no T3 line names a row; hdrcheck / ppcheck n/a.
- Lead (NAME_FIXES): 0x00C26240 carries catalog name `CAnimFilterOfGroup::operator()` and a prefix Leaf `??RCAnimFilterOfGroup@` over the made-up
  self `?Call@CAnimFilterOfGroup@@QAEHPAVCAnimationEntry@@@Z`, but its body (`entry+0x360` sub-object call plus GroupCRC) is not the PDB operator()
  (0x0073E940 by vftable + both PDBs). Not touched here; trksim2 shows no move for it.
