# PLAN5 kit P4A_CPT1: CPersistTraits<unsigned char>::TransferBinaryIn home made pick-any (pilot of the CPersistTraits unit), 1 tracker move

PLAN5 agent A, round 17 (2026-12-17). Pilot of the CPersistTraits unit by the coordinator's ruling (S2_SUBDEF-4 address-taking pick-any
route, EXTRA_RULES 757-762): unsigned char has no strong definer and one pick-any copy (0x008008B0), comdat_cmp IDENTICAL.

- **Queue subject:** `land: CPersistTraits<unsigned char>::TransferBinaryIn takes its PDB spelling as a pick-any header inline, 1 tracker move (PLAN5 kit P4A_CPT1)`
- **Body:** `0x00405940 is CPersistTraits<unsigned char>::TransferBinaryIn (Ego_r.pdb + FableWin.pdb ?TransferBinaryIn@?$CPersistTraits@E@@QAEXAAVCMemoryDataInputStream@@AAE@Z), a header inline in retail. The row drops its row-local stream reader stand-in and emits engine/CPersistTraits.h's existing guarded specialization (FABLE_RETAIL_CPERSISTTRAITS_ROUTE_BYTE_READER_PASS26, the body 0x008008B0 already emits) as a pick-any COMDAT through an anonymous-namespace address-taking helper (Fidelity: scaffolding, never called; r16's form, as 0x008C3510). comdat_cmp IDENTICAL to 0x008008B0's copy (selection 2, 144 bytes, sha1 5b057e8d, reloc +53 ReadWithSrcChunkOverflow).`

## Tracker move: 1
| address | from | to | name |
|---|---|---|---|
| 0x00405940 | split_fixable | agree_pdb | `?TransferBinaryIn@?$CPersistTraits@E@@QAEXAAVCMemoryDataInputStream@@AAE@Z` (Ego_r + FableWin) |

## Notes
- No header edit: the existing opt-in already holds the identical body, so a new opt-in would duplicate it. The row takes 0x008008B0's macro set
  (minus FABLE_RETAIL_CPERSISTTRAITS_LONG_BINARY_BODY, which emitted an unrelated CPersistTraits<long> copy).
- The old self spelling `?TransferBinaryIn@?$CPersistTraits@E@@QBEXPAUCMemoryDataInputStreamReader@@PAE@Z` stays on 0x004CBD50 (one name, two
  addresses at HEAD), which the unit kit respells to the signed char spelling.
- Helper symbol: `?AddressOfTransferBinaryInUChar@?A0x........@@YAP8?$CPersistTraits@E@@AEXAAVCMemoryDataInputStream@@AAE@ZXZ` (objdump).

## Gate
- g1 (base 7c778e2a31): KIT_P4A_CPT1_GATES_PASS; LEAFEQ PASS (144 bytes, 1 reloc); STRONGDEF SAME v 0x008008B0 (comdat_cmp IDENTICAL); owner link LNK2005 gained 0; moves 1 expected 1; pk NOADDR 4 gained (non-stopping).
