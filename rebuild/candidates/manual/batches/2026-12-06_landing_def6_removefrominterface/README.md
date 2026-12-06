# DEF round six: four respell runs + b15 (2026-12-06, Account A)

Agent DEF's land_scripted runs, landed with land_check (pre / land / HAND / relabel / tracker / pk / rename / witness; `checks/` in each
`2026-12-06_landing_def6_*` folder), then batch b15 (`../2026-12-06_landing_def6_b15`).
- **removefrominterface (4 rows, one unit):** 0x00A0D2D0 `?RemoveFromInterface@CAInputProcess@@QAEXXZ` and 0x00A0D3D0 `??1CAInputProcess@@UAE@XZ`
  on CAInputProcess.h; 0x0048CEC0 `??1CInputProcessZTarget@@UAE@XZ` and 0x0048CEA0 `??_GCInputProcessZTarget@@UAEPAXI@Z` (FableWin player.obj;
  members +0x38/+0x30/+0x28 = Ego_r CInputProcessZTarget PTarget / PHeroCombatDef / PCreature) as thin rows of the 0x00488D10 TU.
  Table: delete the CInputProcessManagerCalls stand-in and the three nf303 census-entry-51 lines (the two WRONGCLASS deletes, witnessed by
  0x0048B560 / 0x0048B600 outside the run, moved by the coordinator to HAND_TABLE_CHANGES), add the six CAInputProcess vftable slots and
  `??1CInputProcessZTarget@@UAE@XZ 0048cec0`. 0x00A0D3D0 now has exactly one spelling: **T3_PORT_QUEUE nf303 line for 0x00A0D3D0 removed**
  (census re-derived by DEF at 478e3f6186: 13 lines, 10 already gone, 3 fixed here).
- **opensell:** 0x005AC0EE -> `?OpenActualSellInventoryPC@CTCInventoryTrade@@QAEXXZ` (new add-only opt-in `_OPENACTUALSELLINVENTORYPC`;
  70 includers of CTCInventoryTrade.h regraded: MATCH 7 / RELOCATION_MATCH 63, all PASS). Table: add ConstructActualSellInventoryPC 005a4cdd.
- **openphotojournal:** 0x0055DDF0 -> `?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ`; table: delete the AddToInterfaceBase stand-in,
  add CreateScreen 0055dc00; relabel.
- **deletecomponents:** 0x0059C8AE -> `?DeleteComponents@CTCInventoryTrade@@QAEXXZ`, ported onto CTCInventoryTrade.h + NUISystem headers
  (HEADER_POLICY -> PASS). HAND: rewitness `?g_frontEndNodeList@@3UCNodeList@@A 013b8a98` to 0x00621C80 (that made-up name is queued:
  `PRIORITY def6` 0x013B8A98).

**Gates.** pre OK x4; land 4 / 1 / 1 / 1 landed, 0 held, multi-target 22 -> 22; tracker: exactly the 7 expected moves (00a0d2d0, 00a0d3d0,
005ac0ee, 0055dc00, 0059c8ae split_fixable -> agree_pdb; 0048cea0 rtti_identified -> agree_pdb; 0055ddf0 agree_unverified -> agree_pdb),
agree_pdb 33,370; rename OK x4; witness 0 missing (removefrominterface control 8/8; derived slot adds dry-run only, not applied:
`SLOT_TABLE_CHANGES_derived_not_applied.tsv`). pk: R524-1 NOADDR notes only, except:

**RN-DEF6-1 (coordinator):** pk stopped on NF532-4 for 0x0048CEC0 / 0x0048CEA0: their objects carry a pick-any
`??_GCInputProcessJumpingAndRolling@@UAEPAXI@Z` that reads NEQ at table address 0x0048D390 (leafref n, reach n). Accepted: both rows are,
like the landed thin rows 0x0048B560 / 0x0048B600, the single line `#include ".../CPlayer_InitInterfaces_00488d10.cpp"`, so their objects
equal objects already in the build (and the TU row 0x00488D10 itself). The copy is "gained" only against HEAD's stand-in objects for these
two addresses; no copy new to the link is added, so no other row's link can change (NF532-4's concern). The landed 0x0048D390 row stays its
definer. The NEQ is debt of the 0x00488D10 TU (the TU's compiler-generated `??_G` for CInputProcessJumpingAndRolling).
