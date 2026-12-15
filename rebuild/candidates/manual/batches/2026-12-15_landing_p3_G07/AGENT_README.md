# PLAN3 kit G07: CEnvironmentSpellEffectInterpolator::FrameUpdate calls its five callees by their PDB names, and the four setter homes use the shared header

Staged and gated; nothing landed. This is S2_RBP-6, widened as the coordinator approved. 0x006B8640 was a whole local model, not one
declaration: it bound five made-up callee spellings, and the four setter homes were local models too.

## Headers (declaration-only opt-ins)
- **engine/CEnvironmentSpellEffectInterface.h**, `FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETTERS`: the four record setters
  (Ego_r 0x008C48F0 / 0x008C49C0 / 0x008C49F0 / 0x008C4A40, FableWin 0x02A56D40 / 0x02A56FF0 / 0x02A57040 / 0x02A57120).
- **engine/NScreenEffect_CScreenEffectPriorityStack.h** FULL branch, `FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CURRENTPARAMS`:
  - `Process()` (Ego_r 0x008C2D60 / FableWin 0x02A59D20, retail 0x00880E50);
  - the four FableWin inline accessors: GetCurrentRadialBlurParams 0x0246D2B0, GetCurrentRadialBlurPosParams 0x0246D2E0,
    GetCurrentDisplacementParams 0x0246D310 (returns CRGBFloatColour) and GetCurrentScreenFilterParam 0x0246D350.

## Rows (in place)
| row | was | now |
|---|---|---|
| 0x006B8640 CEnvironmentSpellEffectInterpolator::FrameUpdate | a local interface / stack / interpolator model | engine/CEnvironmentSpellEffectInterpolator.h FRAMEUPDATE over the FULL stack and the interface header |
| 0x00884E90 SetRadialBlurParams | local model | shared header (self unchanged) |
| 0x00884F60 SetRadialBlurPositionParams | local model | shared header (self unchanged) |
| 0x00884F90 SetDisplacementMonochromeEffectColour | self `..@QAEXABUSColourF_00884f90@@_N@Z` on a local SColourF / padded model | self `..@QAEXABVCRGBFloatColour@@_N@Z` (Ego_r + FableWin) on the shared header |
| 0x00884FE0 SetScreenFilterParams | local model | shared header (self unchanged) |

0x006B8640's callees, each bound to the address the census reads:

| was | now | address |
|---|---|---|
| `?FrameUpdate@CScreenEffectPriorityStack@@QAEXXZ` | `?Process@CScreenEffectPriorityStack@NScreenEffect@@QAEXXZ` | 0x00880E50 |
| `?SetRadialBlurParams@..@@QAEXABUCRadialBlurParams@@_N@Z` | `..ABUCRadialBlurParams@1@_N@Z` (nested record) | 0x00884E90 |
| `?SetRadialBlurPositionParams@..ABUCRadialBlurPositionParams@@_N@Z` | `..ABUCRadialBlurPositionParams@1@_N@Z` | 0x00884F60 |
| `?SetDisplacementParams@..ABUCDisplacementParams@@_N@Z` | `?SetDisplacementMonochromeEffectColour@..ABVCRGBFloatColour@@_N@Z` | 0x00884F90 |
| `?SetScreenFilterParams@..ABUCScreenFilterParams@@_N@Z` | `..ABUCScreenFilterParams@1@_N@Z` | 0x00884FE0 |

The two tests that spelt the old names are respelt the same way: 0x006B8640's host model and 0x00884F90's SColourF struct.

## Proof (`logs/`)
| gate | result |
|---|---|
| regrade | 5 / 5 MATCH or RELOCATION_MATCH, test PASS (strict headers + strict leaf) |
| 4b header equivalence | 57 includers of the 3 headers; only the 5 kit rows differ |
| 7c objeq_rename | whole-object PASS for all 5. 0x006B8640: 10 map lines, the 5 callees plus its 5 pick-any copies (the four accessors and the CRadialBlurPositionParams copy constructor) under their PDB-qualified names. 0x00884F90: its self |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes. The new self has no other definer |
| owner link | 0 LNK2005 gained (both sides carry one older clash, below) |
| residual census | 0, after 3 RESIDUAL_OK lines. Every text hit is another overload (0x00885070 / 0x008853A0 / 0x00885420), a comment on a propagated manifest label, or a home's own host-side test |
| tracker | 5 moves to agree_pdb: 00880e50, 00884e90, 00884f60, 00884fe0 (split_fixable) and 00884f90 (split_unknown) |

The new 0x006B8640 object's pick-any copies `??0CRadialBlurPositionParams@CEnvironmentSpellEffectInterface@@QAE@ABU01@@Z` and
`??0C3DVector@@QAE@ABV0@@Z` are comdat_cmp IDENTICAL to the landed copies in 0x00881690, 0x00882C90, 0x00885680 and 0x00885A80
(OWNER_DEFINERS).

**Finding G07-1 (older, not this kit's):** 0x00881690 InsertRadialBlurEntry defines the CRadialBlurEntry copy constructor out of line
(strong), and so does its home 0x00882C90. That is a live LNK2005 at HEAD. Both PDBs put both in Screen_Effect_Priority_Stack.obj. It
goes to the next kit, which works on the same header's FULL branch.

## Tables
5 replace lines (0x006B8640 was each old spelling's only binder). 0x00884F90's self line is replaced (OWNERS / SELF_SYMBOLS).

## Landing
Independent of G06. EXPECTED_MOVES lists the 5 moves.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G07 \
      "land: 0x006B8640 CEnvironmentSpellEffectInterpolator::FrameUpdate calls Process and the four record setters by their PDB names on the shared headers, and the setter homes leave their local models (PLAN3 kit G07)" \
      "PLAN3 G07 (S2_RBP-6): objeq x5, 5 table replaces, 0x00884F90 self respelt, 5 moves to agree_pdb."
