# Landing DEF38 (2026-12-07): the R37-1 slot owners (sa / sb / sm), the AddItemToInventory slot order (mg), 0x008B3350 (ov), the CTCInventoryExperience map chains (mt / ie2)

Landing order sa, sb, sm, mg, ov, mt, ie2 (47 rows).

| record | rows | kind |
|---|---|---|
| this (sa) | CTCInventoryAbilities slot owners 0x005FA39C (port, strict MATCH), 0x005EE418 / 0x005F3DC6 (narrow) | port |
| `..._def38_sb` | NInventory::CTCInventoryBase slot owners 0x0057A230 / 0x004E7D43 / 0x004E7D4D / 0x005BC66F (ports) and 0x005BFB01 / 0x005BDC77 / 0x005BF4ED (narrow); T3 nf378 retired; relabel | port |
| `..._def38_sm` | 0x005FAF10 `vfunc_0` -> `?GetScreenName@CTCInventoryMap@@UBE?AVCWideString@@XZ` (in-place rename); relabel | rename |
| `..._def38_mg` | F37-1: both PASS22 models of NInventory_CTCInventoryBase.h declare the index AddItemToInventory first (VC7.1 reverses the pair, so slot 80 is the `CThing&` overload as in retail); 22 includers regraded identically, incl. the CTCInventoryMagic dtor 0x0072DBE0 and ctor 0x0072DB90 (F38-1) | header fix |
| `..._def38_ov` | 0x008B3350 `vector<CCombatAction>::_M_insert_overflow` on the existing fable_containers.h opt-ins (no header change) | port |
| `..._def38_mt` | the four CTCInventoryExperience map chains (map / `_Rb_tree` / `_Rb_tree_base`) as explicit instantiations on fable_map.h (map spellings FableWin only, one PDB; tree spellings by template structure); 5 made-up binder lines deleted; relabel; DEBT.tsv | port |
| `..._def38_ie2` | 0x0057832D narrow: its four map members typed (4 made-up lines deleted, the 4 map spellings added); CBase slot 0 is GetScreenName, so the made-up `v00` thunk is gone | port (narrow) |

## Rulings
1. **R38-1, accepted:** the narrow ports 0x005EE418 / 0x005F3DC6 / 0x005BDC77 / 0x005BF4ED / 0x005BFB01 / 0x005FAF10 / 0x0057832D (R37-2).
   Each fails strict headers only as it did at HEAD. nf378 retires with sb, because its line asked for the self respell. The full header
   ports stay queued.
2. **R38-2, accepted:** mg's header edit is not add-only, but it fixes retail's slot order. hdrcheck2 is `=same` for every macro but
   `COMPLETE_METHODS_PASS22`, and all 24 includers regrade identically (two are T3-reserved and stay out of the run).
3. **R38-3, accepted:** the 11 hand slot lines in sa / sb / sm, each equal to its target's new self, so none adds a second spelling.
4. **R38-4, accepted:** mt's census debt. The CCodeSectionManager ctor 0x009F0320 emits two unreachable /O2 pick-any copies that read NEQ
   at 0x00579B0A / 0x0057932F after the rename (`..._mt/DEBT.tsv`).
5. **R38-5 (coordinator), accepted as listed debt:** mg's pk finding.
   - 0x0072DB90's object carries a 97-byte pick-any copy of `??1CTCInventoryMagic@@UAE@XZ`, identical in HEAD's object.
   - HEAD had no table address for that symbol, so pk listed it NOADDR. The landed self line of 0x0072DBE0 now maps it, and it reads NEQ
     against retail's 91 bytes.
   - The owner 0x0072DBE0 is landed and RELOCATION_MATCH.
   - A retail-order link proof (R-LINKORDER-1) is queued.
   - mg's witness ran alone (`..._mg/UNEXPECTED_pk.txt`).

## Coordinator checks
Header base unchanged since the agent's worktree (0d2e691d24). land_check pre PASS x7; land 3 + 7 + 1 + 22 + 1 + 12 + 1, 0 held. The hand
slot lines (3 + 7 + 1) were applied after the land, and the hand-line gate confirms them. pk 0 new NEQ apart from R38-5 (sa / sb list
NEQ debt lines also NEQ in HEAD's objects). Witness OK on all seven.

Derived lines:
- **Applied** (`DERIVED_TABLE_CHANGES_applied.tsv` in mt / ie2):
  - mt's 8 self bindings of its new tree / tree-base selves.
  - ie2's `?GetScreenName@CTCInventoryExperience@@UBE?AVCWideString@@XZ` -> 0x0056EEF6, the address that carried the made-up `v00` thunk.
- **Skipped:**
  - ie2's CONFLICT `v00` line at 0x0057A28B.
  - mg's 15 slot lines, all CONFLICT: stand-in base selves and purecall slots.
  - mg's three hand adds, which would each give an address a second spelling (`..._mg/DERIVED_skipped_second_spelling.tsv`). Their
    respells are queued: 0x005BFA44 to `?GetAllNonEmptyInventoryItems@CTCInventoryBase@NInventory@@ABEXAAV?$vector@...`, and the
    globals 0x0137EE78 / 0x0137EE7C to `?ItemIndex@` / `?ButtonIndex@CInputProcessQuickAccessItems@@0JA` (Ego_d PUB32).

Tracker shows exactly 23 net moves. mt and ie2's moves for the four maps (0x0057986E / 0x00579B0A / 0x0057A0E8 / 0x0057A106) were
measured per run; combined, each goes split_unknown -> agree_pdb directly. agree_pdb is now 33,805.

## Open (`PRIORITY def39`)
- F38-2: the outside binders of 0x005BC66F / 0x005BF4ED / 0x005BFB01.
- F38-3: 0x0057832D's CBase table.
- The dtor 0x005F3CFE (nf334).
- 0x005792BF.
- The nf308 primary bases.
- The narrow rows' header ports.
- The three skipped respells.
- R38-5's link proof.
- Campaign runs 4-5.
