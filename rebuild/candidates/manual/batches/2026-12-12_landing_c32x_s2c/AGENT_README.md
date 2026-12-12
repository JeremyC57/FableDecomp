# C32X run s2c: 0x00C20580 CSoundPlayParameterOverride::ApplyTo (land AFTER s2ci)

Codex pass 32 row with one C32X edit (`$A/ovr/00c20580.cpp`): the Leaf line spells the record as a struct,
`?ApplyTo@CSoundPlayParameterOverride@@QBEXAAUCSoundPlayParameters@@@Z`. That is the spelling landed StartEvent 0x00C12940 binds,
and it matches s2ci's struct header. The body is Codex's, on the shared libpk/CSoundPlayParameterOverride.h. Grading was done in a
worktree shadow carrying s2ci's header (`C32X_OVL`), so this object is the one that lands with s2ci.

| Row | Leaf | Test |
|---|---|---|
| 0x00C20580 | `?ApplyTo@CSoundPlayParameterOverride@@QBEXAAUCSoundPlayParameters@@@Z` | C32X port (`ovr/00c20580_test.cpp`), links the row: 16384 cases. Every WhichParams bit pattern, 8 send-fader masks, source distinct from or equal to the target. Each setter must run exactly when its bit is set. |

- Grades: strict and plain RELOCATION_MATCH. Depends on s2ci's header ruling: with HEAD's `class` header the Leaf would read `AAV` and split 0x00C20580 against StartEvent's `AAU` binding.
- rows/00c20580.cpp is the graded source (`ovr/00c20580.cpp`, equal to the payload's source_cpp); tools/mkfiles.py now refuses a rows/ copy that differs from the graded payload.
- postpk (s2ci + s2c landed, checking s2c): OK (evidence/POSTPK_group.txt; pk prints only the leaf line: the row is not in the catalog, so no row length).
- DESCRIPTIVE_NAMES: 1 line, `one-source:caller-binding`.
- MANIFEST_RELABEL: header only (the manifest already says CSoundPlayParameterOverride::ApplyTo).

## Landing order
After s2ci. TABLE_CHANGES: 20 adds, witness 00c20580. Its 00c1bab0 add was dropped because s2ci's replace already creates that pair.
tabsim (s2ci then s2c): 0 misses.

## Gates (evidence/GATES.txt)
- 00c20580: strict RELOCATION_MATCH PASS, nonstrict RELOCATION_MATCH PASS, purity genuine/genuine, banned -, pdb -, pk [1leaf], link [definers=0 no_object=0 own_dups=0], test links-row.
- About the RELOC_NAME warnings and the "23 moves, 1 new splits" line:
  - The RELOC_NAME warnings are the accessor bindings into the 0x00C1B9C0..0x00C1BC70 record family. Every one of those addresses is already split_unknown at HEAD (three to five names each).
  - The gate line's "23 moves, 1 new splits" is this row alone, without s2ci. The split is 00c1bab0.
- objcheck9's line: the leaf is in no PDB set (DESCRIPTIVE_NAMES), plus the family's unbound accessors.
- fx/gained.py: 0 holds (evidence/GAINED.txt). The object defines only the leaf.

## Tracker (evidence/TRACKER_SIM.tsv = fx/groupsim s2ci + s2c)
- 00c20580 agree_unverified -> agree_descriptive (this run); 00c1bab0 agree_unverified -> agree_descriptive (s2ci). 0 new splits.
- Naming debt: the 20 family addresses each gain one more spelling (ApplyTo's names, which follow the Ego_r CResourceOptions
  fields), all on addresses that are already split. None changes status.
- The family is one rework unit for later: StartEvent 0x00C12940, FillPlayParameters 0x00C35770, the CChickenSign / CMaskedChickenSign
  rows and CRecordBuilder 0x00C16310 each model the record with their own local names.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
