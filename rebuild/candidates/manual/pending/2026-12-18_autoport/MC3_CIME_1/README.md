# Kit MC3_CIME_1: 3 new rows, the NUISystem::CIME ImeUi hooks Callback_free / Callback_DrawRect / Callback_OnChar (missing-code round, MC3)

Producer MC3 (missing-code small-unit track, 2026-12-19). Base commit a6e701f42d (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC3_CIME_1_GATES_PASS`. Nothing committed.

## What the kit does
- **3 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS, LABELS, SELF_SYMBOLS). All three are in the full-link probe's 109
  unresolved code symbols: the landed CIME::Initialise 0x00405650 stores them into the ImeUi hooks (0x0143CF08 / 0x0143CD64 / 0x0143E630).

| address | bytes | leaf | grade |
|---|---:|---|---|
| 0x00404A70 | 8 | ?Callback_free@CIME@NUISystem@@SIXPAX@Z | RELOCATION_MATCH (CRT free) |
| 0x00404D50 | 183 | ?Callback_DrawRect@CIME@NUISystem@@SIXHHHHK@Z | RELOCATION_MATCH (GFAXToVX / GFAYToVY, C2DBoxF, Draw2DBox) |
| 0x00404F00 | 21 | ?Callback_OnChar@CIME@NUISystem@@SIX_W@Z | RELOCATION_MATCH (gIME.PEditBox->AddCharacter, slot 145) |

- Names: Ego_r.pdb + FableWin.pdb publics (public statics of NUISystem::CIME). No descriptive names.
- **Caller respell, spelling only** (coordinator ruling 2026-12-19): CIME::Initialise 0x00405650 declared the three as free functions
  (`?Callback_free@@YIXPAX@Z` etc.). The kit drops those declarations, so the member function now binds the class statics. Its OnChar
  store casts to the hook's `wchar_t` type, because the PDB parameter is the native `__wchar_t` (`_W`). Same bytes: owner regraded
  RELOCATION_MATCH (OWNERS.tsv). reloc_bindings: 3 old spellings deleted and 3 PDB spellings added for the same (target, witness)
  pairs (TABLE_CHANGES.tsv).
- **Header, add-only:** `fable_ime.h` gains the nested opt-in `FABLE_RETAIL_CIME_CALLBACKS_HOOKS` inside `FABLE_RETAIL_CIME_CALLBACKS`,
  in both class branches, with three declarations only. No landed includer defines it. 4b reports 8 includers, of which only the kit rows differ.
- DrawRect uses the shared engine headers: C2DBoxF, CRGBColour, CSystemManager::GetDisplayManager, CDisplayManager::GetRenderManager and
  CRenderManager2D::Draw2DBox. The colour is built in an inner scope after the box, which gives retail's 0x1C frame (y2's slot reused).

## Gate notes
- Tracker: 3 expected moves agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv).
- pk_all: EQ 0, NEQ 0. Six unreached inline copies in DrawRect's object are listed unbooked in `logs/NOHOME_gained.txt`: the C2DBoxF / CRGBColour
  ctors and the GetDisplayManager / GetRenderManager / scoped_ptr / CCountedPointer accessors.
- vtgate2: 1 object with a vftable, OK. Link: 0 LNK2005. Owner link: 0 gained.

## Landing
- Queue subject: `land: MC3_CIME_1, the three NUISystem::CIME ImeUi hooks Callback_free, Callback_DrawRect and Callback_OnChar get manifest rows and byte-matching sources, 3 rows (missing-code kit MC3_CIME_1)`
- Body: `CIME::Initialise stores the three statics into the ImeUi hooks, but they had no manifest line, so the full-link probe found them unresolved. Each new row is plain C++ under its Ego_r + FableWin spelling (3 RELOCATION_MATCH, tests PASS). The caller drops its free-function declarations to bind the PDB statics (same bytes, regraded RELOCATION_MATCH; reloc_bindings respelt). fable_ime.h gains an add-only nested opt-in. 3 tracker moves to agree_pdb, 0 LNK2005.`
