# Plan 3 kit N1_INV1: the inventory swap setters and ForceClearGui take their PDB names, clearing three one-name-several-addresses selves

Staged and gated; nothing landed. PLAN3 N1 round 2, item 2 (the one-name-several-addresses family, TWO_HOMES_TRIAGE.tsv) pilot, with
item 1's answer (`logs/FOLD_NOTE.md`: **retail does not fold identical bodies**, so every address has exactly one right name).
- 7 landed rows change (sources and tests), all below 0x00840000. 2 shared headers gain one opt-in block each (no includer changes:
  185 includers checked, only the kit's 6 rows preprocess differently).
- 7 self respells, 1 new self_symbols line (0x0041CA3E had none). `reloc_bindings.tsv`: no change (the callers already bind every new name).
- **Step 3c: self_symbols symbols at 2+ addresses 1,032 -> 1,029** (`?CObservable_AddExclusiveObserver@@YIXPAUCObservable@@HPAX@Z`,
  `...PAX1@Z` and `?PrepareForLoad@CPlayerGui@@QAEXXZ` each now name one address or none); widened or new 0.
- 7 tracker moves to agree_pdb (6 split_fixable, 1 split_pdb_multi) == EXPECTED_MOVES.
- No row at or above 0x00840000. No N2 symbol (no GetDef / GetSubDef, no S2_SPLIT26 / S2_SPLIT26S address).
- Gated on origin/FullDecomp f79b47a740 (`logs/GATED_AT.txt`); the run ends with `KIT_N1_INV1_GATES_PASS`.

| row | was | now | two sources |
|---|---|---|---|
| 0x0041C965 | `?CObservable_AddExclusiveObserver@@YIXPAUCObservable@@HPAX@Z` (free __fastcall stand-in, local `CObservable`) | `?SetSpellToAssign@CTCInventoryAbilities@@QAEXW4EHeroAbility@@@Z` | FableWin public; Ego_r ui_manager.obj proc 51; callers bind it |
| 0x0041C972 | the same stand-in | `?SetSpellSlotToSwap@CTCInventoryAbilities@@QAEXJ@Z` | FableWin; Ego_r proc 52; callers |
| 0x0041C994 | `?CObservable_AddExclusiveObserver@@YIXPAUCObservable@@PAX1@Z` | `?SetComponentSlotToSwap@CTCInventoryAbilities@@QAEXPAVCComponent@NUISystem@@@Z` | FableWin; Ego_r proc 53; callers |
| 0x0041CA31 | the same stand-in | `?SetThingToAssign@CTCInventory@@QAEXJ@Z` | FableWin; Ego_r proc 54; callers |
| 0x0041CA3E | `?Set@T@@QAEXH@Z` (no self_symbols line) | `?SetThingSlotToSwap@CTCInventory@@QAEXJ@Z` | FableWin; Ego_r proc 55; callers |
| 0x0041CA52 | `?CObservable_AddExclusiveObserver@@YIXPAUCObservable@@PAX1@Z` | `?SetComponentSlotToSwap@CTCInventory@@QAEXPAVCComponent@NUISystem@@@Z` | FableWin; Ego_r proc 56; callers |
| 0x004382C0 | `?PrepareForLoad@CPlayerGui@@QAEXXZ` (also the self of 0x00438460, which keeps it) | `?ForceClearGui@CPlayerGui@@QAEXXZ` | Ego_r player_gui.obj proc 71 (order ClearGui / ForceClearGui / PrepareForLoad v retail); FableWin 0x01A7CAC0; binder 0x0056AD40 |

Each setter is `mov eax,[esp+4] ; mov [ecx+0x134/0x138/0x13c],eax ; ret 4` (offsets = the shared headers' SpellToAssign / SpellSlotToSwap /
PComponentSlotToSwap and ThingToAssign / ThingSlotToSwap / PComponentSlotToSwap). Ego_r folds each CTCInventoryAbilities setter onto its
CTCInventory twin (one VA, two procs); retail keeps the six apart (FOLD_NOTE item 4).

## Route
- **0x004382C0**: in-place respell of the row's own local CPlayerGui model (member renamed; the shared CPlayerGui.h has Ego_r offsets,
  so the local model stays, as at HEAD). OBJEQ under the map.
- **The six setters**: self port onto the shared headers (no row-local class). New opt-ins `FABLE_RETAIL_CTCINVENTORYABILITIES_SWAPSETTERS`
  (engine/CTCInventoryAbilities.h, public, before `private:`) and `FABLE_RETAIL_CTCINVENTORY_SWAPSETTERS` (engine/CTCInventory.h, the
  FABLE_RETAIL_CTCINVENTORY class) declare them with **inline in-class bodies**. The first gate stopped at 6b: the landed caller
  NUISystem::CManager::Action 0x0041E6D3 models the six setters inline in its own local classes and emits pick-any copies of them, so
  strong home definitions would be an LNK2005. As in S2_SELFIX, the homes now emit the same pick-any COMDAT through r16's address-taking
  helper (anonymous namespace, `Fidelity: scaffolding, not retail`, never called). 6b: 6 copies, all comdat_cmp IDENTICAL
  (`logs/COMDAT_CMP_self_*_0041e6d3.txt`). LEAFEQ 6 / 6 (13 bytes each).
- MANIFEST_RELABEL: 0x0041CA3E `_global` SetMember_dword0x138_0041ca3e -> CTCInventory::SetThingSlotToSwap (without it the tracker
  read the row as catalog_standin, FINDINGS N1_INV1-1); 0x004382C0 CPlayerGui::PrepareForLoad -> ForceClearGui.
- File names are unchanged (0x0041CA3E stays `CObservable_AddExclusiveObserver_0041ca3e.cpp`, 0x004382C0 `CPlayerGui_PrepareForLoad_004382c0.cpp`);
  a file rename is a catalog move with no grading effect.

## Why the setter homes are pick-any (inline in the original header)
The coordinator's condition (2026-12-15): pick-any homes are a claim about the original source, so it needs PDB evidence.
- **FableWin.pdb (debug) emits the six setters in a user object, among header inlines of other classes.** FableWin
  `Debug\ui_manager.obj` procs 73-95 follow NUISystem::CManager::Action (proc 70) and are the TU's out-of-line copies of
  header inlines: CTCInventoryWeapons::GetAvailableWeaponsEntries, CTCInventoryAbilities::SetSpellToAssign (76), SetSpellSlotToSwap (77),
  GetSpellToAssign / GetSpellSlotToSwap / GetComponentSlotToSwap (78-80), SetComponentSlotToSwap (81), **CPixelFormat::CPixelFormat (82),
  CRGBColour::SetA (83), CTCHeroStats::GetRenownLevelMaxLevel / GetNumTeleports / SetNumTeleports (84-86), NUISystem::CList::GetPreviousSelected
  (87)**, CTCInventory::GetThingToAssign (88), SetThingToAssign (89), SetThingSlotToSwap (90), GetThingSlotToSwap (91), SetComponentSlotToSwap
  (92), GetComponentSlotToSwap, GetCurrentOpenMenu (93-94), CTCInventoryClothing::SetClothingMappingToMenuEntry (95). CPixelFormat, CRGBColour
  and CTCHeroStats members cannot be defined in ui_manager.cpp, so this run is the header inlines the TU used, and the setters are in it.
  No other FableWin or Ego_r object has them (only ui_manager.cpp calls them).
- Ego_r (release) has the same run (procs 48-58: the CActionParamULONG constructor / `??_G`, the six setters, CManager::SetAssignment*),
  and its ICF folds the CTCInventoryAbilities setters onto the CTCInventory ones, which only a COMDAT allows.
- comdat_cmp: all six copies in 0x0041E6D3's object are IDENTICAL to the homes (selection 2 / 2, 13 bytes, `logs/COMDAT_CMP_self_*`).
- The kit does not edit 0x0041E6D3 (N2's row); its local model already has these inline bodies.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings |
| 3c one name, one address | 1,032 -> 1,029, widened or new 0; descriptive lines left on an old spelling 0 |
| residual census | 0 |
| regrade | 7 / 7 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| header equivalence | 185 includers, 6 differ (the kit's rows only) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| 6b + new-self check | 0 clashes; 7 new selves, 6 defined elsewhere, all identical pick-any copies; 0 debt |
| leaf equality | LEAFEQ 6 / 6, OBJEQ 0x004382C0 |
| owner link (7b) | 0 LNK2005 gained |
| tracker | 7 moves == EXPECTED_MOVES |

## T3
No T3 line is struck or added. The six setters' homes now share their body text with 0x0041E6D3's local model; porting that caller onto
the SWAPSETTERS opt-ins is a header-port item for its own queue (T3_PORT_QUEUE), not needed for this kit.

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_INV1 \
      "land: the six inventory swap setters and CPlayerGui::ForceClearGui take their PDB names, so three stand-in selves no longer name several addresses (PLAN3 kit N1_INV1)" \
      "PLAN3 N1 N1_INV1: 7 self respells (6 onto shared-header opt-ins, LEAFEQ 6 / 6; 1 in place, OBJEQ), 7 tracker moves to agree_pdb, self_symbols multi 1,032 -> 1,029."
