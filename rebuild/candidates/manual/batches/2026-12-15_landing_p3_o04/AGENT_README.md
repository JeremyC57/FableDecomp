# Plan 3 kit o04: GetPDefClassInfo(unsigned long) becomes a header inline with one pick-any COMDAT (r23-1), and 0x009AD580's local pair is std::pair

Staged and gated; nothing landed (rebuilt per the coordinator ruling on o04: no helper). This is an owner port for advisor finding r23-1 (the K overload of CDefinitionManager::GetPDefClassInfo),
in the form the coordinator named: a header inline body, with the copies on the header. It also respells one local model so the copy left
in a row-local model is object-identical. It changes 3 landed rows (0x009AD350 now an Option S thin row of 0x009AD580), one test and one shared header, deletes 1 table line and makes 0 tracker moves
(see the gate log). Gated by `land_check.sh` on origin/FullDecomp (`logs/GATED_AT.txt`); a passing run ends with `ADV_O04_GATES_PASS`
(`logs/land_check.log`).

## Definers at HEAD (r23 census, measured again here)
`?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z` (Ego_r 0x00B05540, FableWin 0x03061D20; protected):
| row | how | COMDAT |
|---|---|---|
| 0x009AD350 (the home, out-of-line copy; no retail call reaches it) | strong out-of-line definition | selection 1 |
| 0x009AFB90 LoadBinaryDefinitions | its own strong out-of-line definition, also expanded inline in the leaf | selection 1, identical to the home |
| 0x009AD580 GetPDefClassInfo(const CCharString&) | row-local model, in-class inline | selection 2; one relocation spelling differs (LowerBound over a global `pair` stand-in) |

## Changes
| file | change |
|---|---|
| `include/engine/CDefinitionManager.h` | New opt-in `FABLE_RETAIL_CDEFINITIONMANAGER_GETPDEFCLASSINFO_INLINE` (with LOADBINARY_PASS29) at the end of the retail branch, just before its `#else`. The block is the landed 0x009AD350 body as an out-of-class `inline` definition. No retail-branch line moves. Header equivalence over the includers is in the gate (step 4b). |
| 0x009AD350 | **Option S thin row of 0x009AD580** (coordinator ruling on o04): the row has no code and no helper. It includes the 0x009AD580 unit, which emits the K overload as a pick-any COMDAT identical to the landed body. Same object, two sources: Ego_r.pdb `.\Release\lib_definition_manager.obj` entries 24 (the K overload, 0x00B05540) and 27 (the CCharString& overload, 0x00B058E0); FableWin.pdb `.\Debug\lib_definition_manager.obj` entries 54 (0x03061D20) and 53 (0x03061CF0). 0x009AD2E0 (the const overload) emits no copy, and 0x009AFB90 is not the parent: its unit is a different object. `OPTION_S.tsv` `009ad350 009ad580`. |
| r23 test of 0x009AD350 | Now links the row object, that is the 0x009AD580 unit. The unit's only undefined symbol is CCRC::Calc (0x004014A0), so the test adds an extern "C" __fastcall fixture behind `/alternatename` that is never reached. |
| 0x009AFB90 | Takes the opt-in; its strong copy is gone, and the leaf expands the header inline as before (LEAFEQ 1344 bytes / 29 relocations). |
| 0x009AD580 | The local CVectorMap model's `pair` becomes `std::pair` (STLport), the spelling every other binder of LowerBound 0x009B2230 uses. This is an in-place respell of the model the row already has. The row also gets its full `// Leaf:` line (it was the bare prefix, which strict leaf matched to the K overload once the symbol order changed). |

## Proof
- comdat_cmp of the K overload, against the thin row's object (the 0x009AD580 unit): 0x009AD580 IDENTICAL, 0x009AFB90 IDENTICAL (selection,
  size, bytes, relocation symbols). `logs/COMDAT_CMP.txt`.
- LEAFEQ v HEAD: 0x009AD350 54 bytes / 1 relocation; 0x009AFB90 1344 bytes / 29 relocations. OBJEQ_RENAME v HEAD for 0x009AD580 (3 map lines:
  LowerBound and the inline Find / end over std::pair).

## Gates (`logs/land_check.log`, origin 388d538bb4)
| gate | result |
|---|---|
| regrade | 4 / 4 RELOCATION_MATCH, test PASS (0x009AD350's rebuilt link test included). 0x009AD350 and 0x009AFB90 pass under strict headers + strict leaf. 0x009AD580 is an `HDR_AS_HEAD.txt` row: it gains no warning (its HEADER_POLICY line goes; `logs/HDR_AS_HEAD_warnings_*.txt`) |
| header equivalence 4b | 1,756 includers: only the kit row 0x009AFB90 (it defines the opt-in) differs |
| rename / leaf equality | OBJEQ_RENAME PASS 0x009AD580 (3 lines); LEAFEQ PASS 0x009AD350 (54 / 1) and 0x009AFB90 (1344 / 29) |
| pk_all | 0 NEQ gained (EQ 29, NOADDR 102) |
| vtgate2 | no vftables |
| owner link 7b | HEAD: the K overload's LNK2005 (0x009AFB90 v 0x009AD350, 0x009AD580 pick-any), 3 lines. After: **0**. 0 gained |
| residual-binder census | 0 |
| tracker | 0 moves, as expected (0x009B2230 keeps its status; the table line deleted is the global-pair stand-in) |

`reloc_bindings.tsv`: **1 delete**, `?LowerBound@...U?$pair@KVCDefClassInfo@CDefinitionManager@@@@ABK@Z` at 0x009B2230. Its only binder,
0x009AD580, is respelt here.

## Device question: resolved
The derived-struct helper of the first o04 is gone. 0x009AD350 is an Option S thin row of the unit that retail compiled it in, so this kit adds no new scaffolding form.

## Landing
This kit is independent of o01-o03. It replaces 0x009AD350 and its test by HEAD sha1.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o04 \
      "land: GetPDefClassInfo(unsigned long) becomes a CDefinitionManager.h inline with one pick-any COMDAT, clearing its LNK2005 (plan 3 kit o04)" \
      "Owner port for r23-1: the three definers emit one COMDAT, comdat_cmp IDENTICAL; 0x009AD580's local pair respelt std::pair."
