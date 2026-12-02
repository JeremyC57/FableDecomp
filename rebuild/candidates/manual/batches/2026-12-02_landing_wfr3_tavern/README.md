# wfr3 landing (2026-12-02): header item F-WN3A-2, unit wh5a_tavern (3 rows, 4 naming moves)

Hand-back: `pending/2026-12-01_wfr3_handback/TAVERN/` (wfh5 unit wh5a_tavern).

## Header

engine/CTavernGameShoveHaPennyDef.h gains the add-only opt-in FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_VIRTUAL_DECLS:
- it declares the Transfer / Copy overrides (retail vftable 0x01242524 slots 18 / 19; Ego_r + FableWin);
- the macro is new, with no prior definer, and the layout is unchanged.

## Rows

- 0x004E108C: respelled from ??1CAIStateGroup_HoverWanderAroundThing to `??1CTavernGameDef@@UAE@XZ`. It now relocates ??_7CDefPointeeBase where HEAD baked the integer 0x01230BA0 (purity baked_address -> genuine).
- 0x004E1105: owner `??0CTavernGameShoveHaPennyDef@@QAE@XZ`, now the header class's implicit ctor through the RN-WN3A-3 `delete new X` harness.
- 0x004E2D89: Option S thin row, respelled to `??_GCTavernGameShoveHaPennyDef@@UAEPAXI@Z` (FableWin, one PDB set).

## Moves

- 0x004DF9CC and 0x004DF9EF: split_fixable -> agree_pdb.
- 0x004E108C: agree_unverified -> agree_pdb.
- 0x004E2D89: rtti_identified -> agree_pdb.
- agree_pdb is now 32,945.

## Bookkeeping

- T3: route4-identity 0x004E2D89 is closed; nf303 700 and nf415 vtable are pulled and restored.
- HOLDS line for 0x004E108C retired.
- HEADER_QUEUE F-WN3A-2 marked done.

## Debt

- D-WH5T-2: standalone tests.
- D-WH5T-3: /alternatename .drectve lines (NF531-1).
- D-WH5T-4: slot 19 Copy -> 0x004EAD02 withheld (R527-1).
- D-WH5T-5: sizeof DIFF HEAD views (NF531-2).
- D-WH5T-6: 0x004E2D54 still calls the untabled ?Dtor@CTavernGameDef.

## Gates

- land_all OK: lander 3/3; tracker exactly 4 moves; pk 0 NEQ; witness control 8/8 (3 through a slot).
- purity genuine.
- multi-target lines 21 -> 21.
- Verifier: landable, may_land all three rows.
