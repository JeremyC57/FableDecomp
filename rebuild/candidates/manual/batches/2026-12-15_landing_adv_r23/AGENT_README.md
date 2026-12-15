# Advisor work kit r23: 0x009AD350 respelt as CDefinitionManager::GetPDefClassInfo(unsigned long) on the shared header (Codex Q6, 2026-12-15)

Codex's Q6 answer (`pending/2026-12-15_codex_answers/q6/`, read as text, nothing run from it) is used here. The made-up
`_unattributed::FindMapValueAt78` row, which had a local map model with eight-byte values, becomes
`?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z` on engine/CDefinitionManager.h, with a typed test. **q6/held**
(AddDefClass 0x009B0AC0 and the two header diffs) **is left out**, as asked. Nothing is landed. Gated by `land_check.sh` on
origin/FullDecomp 88ef04724c. A passing run ends with `ADV_R23_GATES_PASS` (`logs/land_check.log`).

## Name
- Two PDB sets give the name: Ego_r.pdb 0x00B05540 and FableWin.pdb 0x03061D20. It is a protected non-const member returning a pointer
  to the nested CDefClassInfo.
- Ego_r orders it after GetPDefClassInfo(const CCharString&) const (0x00B05200), just as retail orders 0x009AD2E0 before 0x009AD350.
- The old eight-byte value model was wrong. LowerBound 0x009B2230 steps 0x18 (0x009B2269): a 4-byte key plus the 20-byte CDefClassInfo,
  which is how the shared header lays out the map at +0x78.

## Changes
| item | change |
|---|---|
| source | `unattributed_FindMapValueAt78_009ad350.cpp` deleted. `CDefinitionManager_GetPDefClassInfo_009ad350.cpp` added: Codex's q6 text with a header comment, using the landed 0x009AD2E0's opt-ins plus FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_QUERIES, which already declares the overload. No header edit. |
| test | old test deleted. New `CDefinitionManager_GetPDefClassInfo_009ad350_test.cpp`: links the row object and calls the exact linker name, with 24-byte typed pairs. It checks present CRCs (address of the pair's value), absent CRCs (below, between, above) and an empty map. |
| catalog | Module `_unattributed` -> `CDefinitionManager`, Source, TestSource |
| oracle / manifest | name -> `CDefinitionManager::GetPDefClassInfo` |
| table | `delete ?LowerBound_009b2230@CEntryMap@@QAEPAUSEntry@@ABK@Z @ 009b2230`, a stand-in spelling that only this row bound (witness 009ad350). The row now binds the CVectorMap<unsigned long, CDefClassInfo> LowerBound spelling the table already maps to 0x009B2230. **reloc_bindings.tsv changes by that one deleted line.** |
| tracker | 009ad350 standin -> agree_pdb (EXPECTED_MOVES) |

- **Binders:** none. No retail code calls 0x009AD350 out of line: a scan of every E8 / E9 and every dword found nothing. 0x009AD580 and
  0x009AFB90 expand it inline. So no caller needs respelling.

## Gates (`logs/land_check.log`)
- Strict headers + strict leaf: 1 / 1 MATCH or RELOCATION_MATCH with test PASS.
- LEAFEQ v HEAD object: PASS (54 bytes, 1 relocation; map 2 lines, the rename).
- pk_all: 0 NEQ.
- vtgate2: no vftables.
- Owner link: the row object with the census definers 009ad580 and 009afb90. **0 LNK2005 symbols gained.**
  - The one symbol, the K overload, was already a HEAD LNK2005: 009afb90 defines it strongly, against 009ad580's pick-any copy.
  - With this row it gains a third definer, the row's strong out-of-line copy.
  - Logs: `logs/LINK_owners_*_lnk2005.log`.
- Tracker: 1 move, expected 1. Residual census clean.

## Booked (FINDINGS.tsv r23-1)
0x009AFB90's row defines GetPDefClassInfo(unsigned long) strongly, with bytes and relocations identical to this row's. 0x009AD580
emits a pick-any copy. Retail has the body once, at 0x009AD350. The owner-pattern fix is R3 debt, kept out of this kit:
- a header inline body under a switch;
- 0x009AD350 in the pick-any form;
- the two copies on the header.

## Landing
Independent of the other kits. `KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv`, kit r23.
