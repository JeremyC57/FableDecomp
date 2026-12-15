# Plan 3 kit o04: GetPDefClassInfo(unsigned long) becomes a header inline with one pick-any COMDAT (r23-1), and 0x009AD580's local pair is std::pair

Staged and gated; nothing landed. This is an owner port for advisor finding r23-1 (the K overload of CDefinitionManager::GetPDefClassInfo),
in the form the coordinator named: a header inline body, with the copies on the header. It also respells one local model so the copy left
in a row-local model is object-identical. It changes 3 landed rows and one shared header, deletes 1 table line and makes 1 tracker move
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
| 0x009AD350 | Takes the opt-in; its own definition is gone. A scaffolding helper takes the member's address so the object emits the pick-any COMDAT. The member is protected, so the helper is a derived struct in an anonymous namespace with an out-of-line static `Get()` (`Fidelity: scaffolding, not retail`, never called). Kit r16's free-function form cannot name a protected member. |
| 0x009AFB90 | Takes the opt-in; its strong copy is gone, and the leaf expands the header inline as before (LEAFEQ 1344 bytes / 29 relocations). |
| 0x009AD580 | The local CVectorMap model's `pair` becomes `std::pair` (STLport), the spelling every other binder of LowerBound 0x009B2230 uses. This is an in-place respell of the model the row already has. The row also gets its full `// Leaf:` line (it was the bare prefix, which strict leaf matched to the K overload once the symbol order changed). |

## Proof
- comdat_cmp of the K overload, in each new object against 0x009AD350's new COMDAT: 0x009AFB90 IDENTICAL, 0x009AD580 IDENTICAL (selection,
  size, bytes, relocation symbols). `logs/COMDAT_CMP.txt`.
- LEAFEQ v HEAD: 0x009AD350 54 bytes / 1 relocation; 0x009AFB90 1344 bytes / 29 relocations. OBJEQ_RENAME v HEAD for 0x009AD580 (3 map lines:
  LowerBound and the inline Find / end over std::pair).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 3 / 3 RELOCATION_MATCH, test PASS. 0x009AD350 and 0x009AFB90 pass under strict headers + strict leaf. 0x009AD580 is an `HDR_AS_HEAD.txt` row (strict leaf): its three SHARED_HEADER_AVAILABLE lines and its HEADER_POLICY line are the same at HEAD and after (`logs/HDR_AS_HEAD_warnings_*.txt`) |
| header equivalence 4b | 1,757 includers via 19 headers: only the two kit rows that define the opt-in differ |
| rename / leaf equality | OBJEQ_RENAME PASS 0x009AD580 (3 lines); LEAFEQ PASS 0x009AD350 (54 / 1) and 0x009AFB90 (1344 / 29) |
| pk_all | 0 NEQ gained (EQ 27, NOADDR 102) |
| vtgate2 | no vftables |
| owner link 7b | HEAD: 1 LNK2005 symbol (the K overload: 0x009AFB90 v 0x009AD350, 0x009AD580 pick-any), 3 lines. After: **0**. 0 gained |
| residual-binder census | 0 |
| tracker | 0 moves, as expected (0x009B2230 keeps its status; the table line deleted is the global-pair stand-in) |

`reloc_bindings.tsv`: **1 delete**, `?LowerBound@...U?$pair@KVCDefClassInfo@CDefinitionManager@@@@ABK@Z` at 0x009B2230. Its only binder,
0x009AD580, is respelt here.

## Open device question (coordinator)
The 0x009AD350 helper is a **derived struct with an out-of-line static** that takes the protected member's address. The r16 / r25 forms
are free functions, which cannot name a protected member. No landed precedent was found. The alternative with no new device is an
Option S thin row: 0x009AD350 graded from 0x009AFB90's unit, which already emits the identical pick-any COMDAT. That needs r23's
link-subject test rebuilt, because the unit's object leaves many symbols undefined. Hold this kit or take the alternative as you rule.

## Landing
This kit is independent of o01-o03. It pins the post-r23 sha1 of 0x009AD350.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o04 \
      "land: GetPDefClassInfo(unsigned long) becomes a CDefinitionManager.h inline with one pick-any COMDAT, clearing its LNK2005 (plan 3 kit o04)" \
      "Owner port for r23-1: the three definers emit one COMDAT, comdat_cmp IDENTICAL; 0x009AD580's local pair respelt std::pair."
