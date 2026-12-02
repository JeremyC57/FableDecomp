# wfr3 landing (2026-12-02): closure pool C05, 3 binder rows, 4 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C05/`.

- Rows: 0x006C04B0 (calls ?SetDressLevel on the PDB class), 0x007F50B0 (calls the virtual
  ?OnInitialActivate@CTCSoundAtmosphere@@UAEXXZ; its own self stays the pre-existing placeholder ?vfunc_6@CTCSoundAtmosphereVillage,
  follow-up: the PDB override ?OnInitialActivate@CTCSoundAtmosphereVillage@@UAEXXZ), 0x008A99F0 (SetAllCarriedThingsAsBypassFilter).
- Moves: 0x006C0330 0x006C04B0 0x007F53A0 0x006A2520 split_fixable -> agree_pdb; agree_pdb 32,890.
- Pulled by the verifier: 0x0077CDE0 (keeps the row-local CTCHighlightItem_Methods stand-in although engine/CTCHighlightItem.h declares
  HandleMessage; re-port) and 0x0121EF30 (would define ?g_DoorTypeSymbolMap@@3VCSymbolMap@@A, a made-up name where Ego_r has
  `anonymous namespace'::DoorTypeSymbolMap; re-port with the PDB name).
- Gates: land_all OK; tracker exactly 4 moves; pk one reach-only NEQ (GetPItem<CThingBuilding>) that HEAD's object already has (debt);
  purity genuine; multi-target 21 -> 21. The witness-derived slot add is not applied (stand-in).
