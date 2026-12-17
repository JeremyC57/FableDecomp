# Kit P4B_R16A (respell_batch.py --headers): CDefPointer<const T> out-of-line adopting Reset copies onto their FableWin names

Agent B, PLAN5 round 16 (brief work order item 1; coordinator ruling 4 of 2026-12-17, refined in the round-16 brief). Unit:
D5_shared_counted_pointer (assign/b), group `?Adopt@CIVCP@@QAEXPAUObj@@@Z`.

## Header: engine/CDefPointer.h (guarded add-only opt-in)
- New `#elif defined(FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT)` branch between the existing `FABLE_RETAIL_CDEFPOINTER_RESET` body (AddRef
  form, row 0x00779CD0, unchanged) and the default declaration `void Reset(T*);`: `Release(); Object = const_cast<CDefPointeeBase*>(
  static_cast<const CDefPointeeBase*>(object));` with no AddRef, the 45-byte adopting body of all 36 byte-identical copies (round 14).
- `FABLE_STATIC_ASSERT_AT(180, ...)` is already pinned, so the added lines change no other object.
- Header equivalence (respell_batch --headers, the gate's step 4b reading): 9,165 includers reached through 507 headers, 8 differ = the
  8 kit rows (they define the macro); 0 non-kit includers differ.

## Rows: 8 (8 self respells of the shared stand-in `?Adopt@CIVCP@@QAEXPAUObj@@@Z`)
All are unreferenced out-of-line COMDAT copies (E8/E9 scan this round: no caller). Each row defines `FABLE_RETAIL_DEF_CLASS_BASE`,
`FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT` and the T header's own macros, then `template void CDefPointer<const T>::Reset(const T*);`, under its
FableWin.pdb name `?Reset@?$CDefPointer@$$CBV<T>@@@@QAEXPBV<T>@@@Z` (one PDB, owner rule 2026-11-30). TU by bracketing agree_pdb anchors;
the module's other counted-pointer Reset names were checked (tc_spot_light also lists CCountedPointer<CTCSpotLight::CSpotLightInfo>::Reset,
whose copy is the different 103-byte body at 0x007323D0, so the count stays one 45-byte copy for one name). Tests are self-contained
behaviour models (`DefPointerModel`), as in P4B_R14A.
- proven (count-equal, one name and one copy in the TU): 0x006B0F70 CPhysicsDef (tc_physics_base), 0x006CA6C0 CHeroTitleDef (tc_hero),
  0x00732550 CSpotLightDef (tc_spot_light), 0x00781280 CFlammableDef (tc_flammable), 0x007A31D0 CSpecialAbilitiesLightningSpellDef
  (tc_will_lightning; the define block of the landed sibling 0x007A09B0, as the bare header ran past 500 s).
- placement guesses (module-order, `rebuild/oracles/placement_guesses.tsv`, 3 lines): 0x005D9E50 CThingBaseDef (tc_inventory_item copy 1 of
  2), 0x006ADE10 CHeroCombatDef / 0x006ADE40 CPlayerMovementDef (thing_player_creature copies 1, 2 of 2). No agree anchor lies between the
  copies of either pair.
- Catalog: ORACLE_EDITS.tsv (8 `name` lines `CDefPointer<const T>::Reset`) and CATALOG_EDITS.tsv (8 `Module` lines `CDefPointer<const T>`),
  as in P4B_R14A. DECISIONS.tsv: 8 lines, `decisions_check --pending --rows`: all pass. placement_guesses staged = the landed file (with
  P4B_R14A's lines) plus these 3 lines.
- Each row's object also carries the select-any `?Release@?$CDefPointer@$$CBV<T>@@@@QAEXXZ` copy; for these 8 it is EQ to retail's copy.

## Measured, not built, or left (T3_ADD.tsv: 1 line)
- 0x005D9FF0 CInventoryItemDef (tc_inventory_item copy 2 of 2): the Reset leaf is EQ, but its Release copy is the `mov [esi],0` form and
  retail's picked copy 0x004D69BC is the size-optimised `and [esi],0` form of another TU (optimisation mode only): T3 per the gate rule.

## Tracker moves: see EXPECTED_MOVES.tsv (= the tracker dry run, `logs/tracker_dry.txt`)
8: 5 standin -> agree_pdb (0x006B0F70, 0x006CA6C0, 0x00732550, 0x00781280, 0x007A31D0), 3 standin -> agree_descriptive
(placement_guesses: 0x005D9E50, 0x006ADE10, 0x006ADE40).

## Passed / failed / unopened
D5 CDefPointer Reset(const T*): 8 passed, 1 to T3 (opt-mode Release copy), 0 unopened.

## Gate
Gated at 2112f5f022 (`/tmp/claude-0/s/998039617953/scratchpad/gate_slot.sh bash gate16.sh`): `KIT_P4B_R16A_GATES_PASS` (436 s; log
`logs/gate.log`). Step 4b: 8,851 includers, 8 differ (kit rows only). Step 5: pk_all EQ 6, NOADDR 2, NEQ 0; 2 no-home Release copies listed
(unbooked, unreached: CThingBaseDef, CHeroTitleDef; `logs/NOHOME_gained.txt`). Step 6b: 3 pre-existing outside copies listed (see FINDINGS.md).
Step 8: moves 8 = EXPECTED_MOVES 8.

## Landing
- **Queue subject:** `land: 8 CDefPointer<const T> out-of-line adopting Reset copies onto their FableWin names behind a per-row CDefPointer.h opt-in (5 one-PDB, 3 with a recorded placement guess), 8 tracker moves (PLAN5 kit P4B_R16A)`
- **Body:** `D5 (ruling 4): engine/CDefPointer.h gains the guarded add-only opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT (Release, then store with no AddRef); 0 non-kit includers change. The unreferenced 45-byte Reset copies of tc_physics_base, tc_hero, tc_spot_light, tc_flammable, tc_will_lightning, tc_inventory_item and thing_player_creature become explicit instantiations under their FableWin.pdb names. 0x005D9FF0 goes to T3 (its Release copy differs from retail's only by optimisation mode).`
