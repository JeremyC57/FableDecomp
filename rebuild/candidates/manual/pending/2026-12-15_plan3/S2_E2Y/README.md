# Plan 3 kit S2_E2Y: four RTTI-identified virtuals take their PDB virtual spellings (E2, batch 6)

Staged and gated; nothing landed. N2 round 13, PLAN3 family E2 (`rtti_identified`, letters and PDB types; KIT_LINES.tsv), S2_E2W / S2_E2X's shape.
Built with `naming_batch/respell_batch.py` (prep on a clean tree, scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 4 landed rows change, all at or above 0x00840000. Every row is its own self only (census at 2f36a89b52: 0 binders each). No test changes.
- `reloc_bindings.tsv`: 4 adds (the new selves, witnessed by their rows). `self_symbols.tsv`: 2 added, 2 replaced.
- 4 tracker moves (rtti_identified -> agree_pdb).
- No header, catalog, label or descriptive change. No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row
  is touched. No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 7b0fc989ea, the tip with S2_PAX landed (`logs/GATED_AT.txt`; origin has since moved only by an EXTRA_RULES docs commit).
  The run ends with `KIT_S2_E2Y_GATES_PASS` (`logs/land_check.log`).

## The change (Ego_r.pdb + FableWin.pdb name sets, each target found in both; RTTI vftable slot)
| address | was | now | how |
|---|---|---|---|
| 0x0094B740 CAIStateGroup_SitInPub::Update | `UAEXXZ` | `?Update@CAIStateGroup_SitInPub@@MAEXXZ` | the derived override moves under `protected:` |
| 0x00860300 CVillageTaskSecuritySweep::IsValid | `QBE_NXZ` | `?IsValid@CVillageTaskSecuritySweep@@UBE_NXZ` | the shared header's polymorphic branch `FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP` (define block of the landed sibling 0x00860410) in place of the flat donor plus a derived plain member; HasBecomeInvalid stays at +0x30 |
| 0x00892810 CGameScriptInterface::ShowOnScreenMessage | `QBEXJABVCCharString@@JJ@Z` | `...@@UBEXABVC2DVector@@ABVCCharString@@ABVCRGBColour@@1@Z` | virtual, PDB parameters (const C2DVector&, const CCharString&, const CRGBColour&, const CCharString&), forward-declared |
| 0x00896120 CGameScriptInterface::TryToRespawnDefNamed | `...ABVCCharString@@J@Z` | `...@@UBE?AVCScriptThing@@ABV2@ABVCCharString@@ABVC3DVector@@@Z` | virtual, PDB `const C3DVector&` position, forward-declared |

0x00892810 identity: both PDBs have three overloads of the member (Ego_r 0x008CF8D0 `(CCharString, float)`, 0x008CF900 `(CCharString, CCharString,
CCharString, float)`, 0x008CF960 the C2DVector one). The other two are the landed selves 0x00892780 and 0x008927B0, so 0x00892810 is the third, and
the retail order matches the Ego_r order. Its body passes three words after the text, matching the three reference arguments.

For 0x00892810 / 0x00896120, the stand-in callees (0x0043A2A0 `CGameUI_Retail::ShowOnScreenMessage`, 0x0065B349 `CTCVillage_Retail::TryToRespawnDefNamed`,
both below 0x00840000) keep their HEAD spellings. They take each reference's address as the same 32-bit word they took before.

Bytes and relocations are unchanged under the map: OBJEQ_RENAME with 1 map line per row. Before build, the new objects' COMDAT lists were compared with
HEAD's: the only change per object is the self's name (same size and same bytes+relocation hash). Each row carries a `Name fix (PLAN3 S2_E2Y ...)`
note, and its `// Leaf:` line is the full PDB spelling. That completes the bare `ShowOnScreenMessage` / `TryToRespawnDefNamed` leaves.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 4 staged sources, 0 gained warnings |
| tables | 4 adds, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028, 0 widened or new; 4 respelt selves, 0 descriptive lines left on an old spelling |
| 3d (orphan census) | 2 symbols lose their last address (the old ShowOnScreenMessage and TryToRespawnDefNamed selves); 2932 candidate objects, 0 define or reference them |
| 3b (residual binders) | 0, with respell_batch's 4 RESIDUAL_OK lines (the text hits are other overloads, virtual callers and host tests; the census pairs show none binds an old spelling) |
| regrade | 4 / 4 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0; 3 owner NEQ copies unchanged from HEAD |
| no-home copies | 0 gained: 0 stopping, 0 listed, 0 booked |
| vtgate2 | 1 object with a vftable (0x00896120's row-local `??_7CScriptThing`): owner verdict unchanged from its HEAD object (BAD at HEAD, nf328), so OK |
| 6b | 0 clashes, 0 HEAD debt; no selection change; new-self check: 12 candidate objects read, none defines a new self |
| rename equality | OBJEQ_RENAME PASS 4 / 4 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 4 moves = EXPECTED_MOVES, rtti_identified -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: each address goes from its one self spelling to its one PDB self (no binders). LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 0 listed, 0 booked (no NOHOME_BOOK.tsv).
- Orphan census: 2 symbols (the old 0x00892810 / 0x00896120 selves, which had self_symbols lines), 2932 candidate objects, 0 definers or referrers. The old
  0x00860300 / 0x0094B740 selves had no table or self_symbols line, so 3d does not list them. The census pairs show 0 binders for either, and only the
  row's own object defined each.

## T3
Fixes no T3 line and adds none. 0x00896120's row-local CScriptThing model stays booked by nf328, unchanged.

Held out of this batch: the four AssignCreatureToTask rows 0x00860560 / 0x00860750 / 0x00860C00 / 0x00860E20, for T3 `plan3_S2_03 0x00860560 header port`
(the PDB `const CThing&` needs the CThing hierarchy). Their objects also carry a row-local `??_7CIntelligentPointer` that vtgate2 reads BAD at HEAD.

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_E2Y \
      "land: four RTTI-identified virtuals take their PDB virtual spellings, with ShowOnScreenMessage and TryToRespawnDefNamed taking their PDB reference parameters (PLAN3 kit S2_E2Y)" \
      "PLAN3 N2 S2_E2Y: objeq_rename 4 / 4, 0 LNK2005, 4 tracker moves (rtti_identified -> agree_pdb), 4 table adds, self_symbols 2 added + 2 replaced."
