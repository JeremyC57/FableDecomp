# Landing DEF6 b1-b4 (2026-12-06): 7 def-lane rows

Agent DEF6's hand-back (worktree base 36c8480510). 8 rows matched; **7 landed**, all RELOCATION_MATCH under strict headers and strict leaf,
test PASS. No address gained a second spelling; one new binding (b2's table line, below).

| batch | landed | held |
|---|---|---|
| b1 | 0x00433080 CFrontEndDef::Alloc, 0x0045D613 CHeroPostcardGeneratorDef::Alloc | 0x00432E00 NUISystem::CUIIconsDef::Alloc (ruling 1) |
| b2 | 0x008F5D40 NHitLocationCodelets::HLCStrawDummy, 0x0056E974 CancelUndoStat | |
| b3 | 0x0062A050 CWorld::EAChargeUpWillSpell, 0x0062C570 CWorld::EAControlledCreatureLightning | |
| b4 | 0x00636B70 CPlayer::InitModePCProjectileWeaponThirdPersonAiming | |

Header: `FABLE_RETAIL_CFRONTENDDEF_ALLOC` in engine/CFrontEndDef.h (add-only; hdrcheck2 default and every existing macro `=same`). Its 7
includers preprocess identically with and without it (clang -E -P; the overlay was confirmed picked up with the macro defined).
Table: b2 adds `?s_hit_animation_priority@?1??HLCStrawDummy@...@4JA` -> 0x013BAFF0 (witness 0x008F5D40), a descriptive name for a
function-local static (zero-initialised; only 0x008F5D40 touches it); line added to `rebuild/oracles/descriptive_names.tsv`.
Coordinator object check (ruling 9): every undefined external and every `.rdata` relocation target of each object is a PDB-set, bound or
landed name, or a `??_G` / `??_E` / `??_R`: 0 problems.

## Rulings on RULINGS_NEEDED.tsv
1. **Vftable slots that name a PDB spelling where the landed row is a stand-in.** Slot 0 (`??_G`) is accepted, as BEH7 ruling 2 / BEH8
   ruling 7 (R524-1: a NOADDR copy may land), so **0x0045D613 lands** (its only such slot is `??_GCHeroPostcardGeneratorDef@@UAEPAXI@Z`, over
   the stand-in at 0x00456948). A non-slot-0 entry holds the row until the stand-in is respelt (BRIEF_BEH8 rule): **0x00432E00 is held** on
   slot 20 `?GetSizeofClass@CUIIconsDef@NUISystem@@UAEKXZ`, landed at 0x00431C20 as `?GetSizeofClass@CUIIconsDef@@QAEHXZ`. The three respells
   are queued (`PRIORITY def9`); 0x00432E00 rides BEST AFTER the 0x00431C20 run.
2. **0x00404C70 CIME::ProcessWinMessage, DXUT IME callees (0x00CB48A0 ImeUi_ProcessMessage, 0x00CB3570 ImeUi_ToggleLanguageBar).** Not
   `toolchain_library`: that grade covers bytes the linker copied from a VC7.1 library or a vendor's shipped `.asm`, and DXUT's ImeUi is SDK
   *sample source* compiled into the exe. Its functions are ordinary rows: name them from the SDK's `ImeUi.h` / `ImeUi.cpp` (with the
   catalog name as the second source), in the SDK's linkage and signature, and land them as C++. 0x00404C70 is held until both callees are
   bound under those names.

## Notes
- 0x013B8B04 `g_pUndoYesNoDialog` is bound under two type spellings (`PAVCComponent@NUISystem@@` witness 0x00570009, `PAVCYesNo@NUISystem@@`
  witness 0x0056E866); no PDB set carries the global. b2 adds a second emitter of the CYesNo spelling (an existing spelling, no new one).
  Queued (`PRIORITY def9`) to settle one spelling from the declaring type.
