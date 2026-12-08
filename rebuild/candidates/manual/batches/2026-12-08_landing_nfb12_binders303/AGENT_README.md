# binders303 (NFB12): the SetHomeBuilding / SetWorkBuilding binder ports (D-NFB11-2, T3 nf303)

After b12a12, the selves of 0x00512210 and 0x00512260 are `?SetHomeBuilding@` and `?SetWorkBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z`. Both names are in Ego_r, FableWin and the Ego_d carve.
Two landed binders still called those addresses through stand-in spellings. This run ports both, and it was built against `$A/base`.
No header files changed, and no test changed (the HEAD tests are standalone models).

## Rows (2)
| row | was | now | how |
|---|---|---|---|
| 0x006C0FD0 CTCBuyableHouse::Evict | `?SetHome@` / `?SetWorkplace@CThingAICreature@@QAEXPAVCThing@@@Z` | `?SetHomeBuilding@` / `?SetWorkBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z` | The row-local CThingAICreature (layout model) declares the PDB methods, with members renamed HomeBuilding / WorkBuilding as in Ego_r. |
| 0x00892E30 CGameScriptInterface::SetThingHomeBuilding | `?AssignHomeBuilding@CThing_Retail@@QAEXPAU1@@Z` | `?SetHomeBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z` | The callee's class now comes from engine/CThingAICreature.h through existing opt-ins (listed below). |

The opt-ins used by 0x00892E30 are:
- the retail CThing chain;
- `FABLE_RETAIL_CTHINGAICREATURE`;
- `_HOMEBUILDING`;
- `_SAVE`, which provides the WorkBuilding member;
- `FABLE_RETAIL_CTCWIFE_MARRY`, which makes SetHomeBuilding declaration-only, so the call targets the out-of-line COMDAT;
- `FABLE_RETAIL_CTHINGBUILDING` together with engine/CThingBuilding.h.

The first version of this row used a local `class CThingAICreature`. Its strict grade was HEADER_POLICY, below HEAD's pass, so I replaced it with the header. The local version is kept in `$A/x/binders303_alt/`.

## Tables
- TABLE_CHANGES.tsv has 3 deletes:
  - `?SetHome@` -> 00512210, witness 006c0fd0;
  - `?SetWorkplace@` -> 00512260, witness 006c0fd0;
  - `?AssignHomeBuilding@CThing_Retail` -> 00512210, witness 00892e30.
- There are no add lines. The PDB pairs are already in the table (witness 00730070), and a second line for the same pair would make apply_table refuse.
- Census: no other landed source binds the three stand-ins. Other 0x0089xxxx rows declare AssignHomeBuilding in their copied CThing_Retail models, but none of them calls it.
- T3_PULL.tsv holds T3 nf303's two lines (0x00512210 and 0x00512260, entries 529 and 530). With them pulled, those addresses have no stand-in binder left.
- There are no SELF_SYMBOLS lines, because the selves did not change. relabel.tsv is empty.

## Gates (evidence/)
| gate | result |
|---|---|
| non-strict | RELOCATION_MATCH x2, as HEAD; the after sandbox gives the same |
| strict | 0x006C0FD0 HEADER_POLICY (as HEAD); 0x00892E30 PASS with LEAF_MISMATCH (as HEAD) |
| relsym | 0 problems |
| pk | 0x006C0FD0 9 NOADDR, as HEAD; 0x00892E30 has no COMDATs beyond its leaf, so the header opt-ins emit no bodies |
| vtgate2 / vtmi | OK |
| ppcheck | same |
| purity | genuine x2 |
| land_check rest | PASS after the claim check |
| witness stage | 0 missing pairs, 0 adds |

No `??_G` / `??_E` was gained, so symeq does not apply.

The tracker shows 2 moves: 0x00512210 and 0x00512260, both split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).

## Not done here: F-NFB11-4 / F-NFB11-5 are not small
- **0x00C36340.** The row is unattributed and has no PDB name: its self is `?OnActivate@CActivator_00c36340@@`, and 0x00C36430 binds it as `?OnActivate@CActionSummonerLightningAttackTarget@@`. Choosing one name needs the class identified, which is research.
- **0x00AD3720 (set<ul> tree operator=).** Its binders 0x00AD6360 (`??4STree_00ad3720`) and 0x00AD6B50 (`??4?$_Rb_tree@KKU?$less@K@std@@@std@@`, 3-arg) model stand-in element types (`N00ad7e80::Element`). Porting them means identifying those element types.
