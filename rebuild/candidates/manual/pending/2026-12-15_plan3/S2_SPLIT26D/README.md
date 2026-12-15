# Plan 3 kit S2_SPLIT26D: five split26 binders call GetSubDef<T> by its PDB name on the shared def headers, and four GetSubDef homes agree

Staged and gated; nothing landed. N2 round 10, work items 2 and 3:
- the split26 homes 0x0073DBE0 (CCreatureModeDef), 0x00778900 (CTimeAppearanceFadeDef) and 0x007E1230 (CAICreatureWillPowerIndicatorDef), whose binders carried a same-TU stand-in body;
- the Kraken home 0x007F16B0, whose binder 0x007F08B0's TU carries the visible noinline generic body.

Summary:
- 5 landed rows change their sources (tests unchanged): 0x0073AF60, 0x0073AFC0, 0x007786F0, 0x007E0E70 and 0x007F08B0. They are below 0x00840000 and are split26 binders assigned to N2. The selves are unchanged.
- 4 shared def headers gain an add-only TYPENAME_INLINE opt-in (FINDINGS -2). Step 4b: 21 includers, only the kit rows differ.
- reloc_bindings: 5 `replace` lines. Each stand-in spelling becomes the PDB template spelling at the same target and witness. No self_symbols or descriptive_names change.
- 4 tracker moves, split_fixable -> agree_pdb: 0x0073DBE0, 0x00778900, 0x007E1230 and 0x007F16B0.
- No excl10 address (26 lines), no N1 / K02 / K02b / n13 row, and no TWO_HOMES_TRIAGE symbol.
- T3 lines fixed:
  - `nf303 0x00778900 port (census)`
  - `nf303 0x007F16B0 port (census)`
  - `nf306 0x007E1230 port (same-TU body)`
  - `nf313 0x0073DBE0 port`
  - `nf312 0x00778610` (the same-TU GFGetValPositionInLimitsLooping stand-in in 0x007786F0) stays open.
- Gated on origin/FullDecomp 241ec75f52 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SPLIT26D_GATES_PASS`.

## Callee respells (two sources each: the home's Ego_r / FableWin GetSubDef<T> name set and its landed Leaf; the binder's retail call target, RELOCATION_MATCH on the home)
| binder | home | was | def header (opt-ins) |
|---|---|---|---|
| 0x0073AF60 CTCCreatureModeManager::SetupDefaultMode | 0x0073DBE0 GetSubDef<CCreatureModeDef> | `??$GetSubDef@VCCreatureModeDef@@@CThingBaseDef@@QBE_NPAV?$CDefPointer@VCCreatureModeDef@@@@@Z` (row-local member template over FindDef_s7r_0) | CCreatureModeDef.h (TYPENAME_INLINE) |
| 0x0073AFC0 CTCCreatureModeManager::SetupInitialMode | 0x0073DBE0 | `?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCCreatureModeDef@@@@@Z` | the same; AvailableIdleModes is the header's std::vector<long> |
| 0x007786F0 CTCTimeAppearanceFade::FrameUpdate | 0x00778900 GetSubDef<CTimeAppearanceFadeDef> | `?GetSubDef@CDefClassBase@@QAE_NPAUCFadeDefPointer@@@Z` | CTimeAppearanceFadeDef.h (VIRTUAL_MODEL, TYPENAME_INLINE) |
| 0x007E0E70 CTCAICreatureWillPowerIndicator::Reset | 0x007E1230 GetSubDef<CAICreatureWillPowerIndicatorDef> | `?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@VCAICreatureWillPowerIndicatorDef@@@@@Z` | CAICreatureWillPowerIndicatorDef.h (VIRTUAL_MODEL, TYPENAME_INLINE) |
| 0x007F08B0 CTCKrakenTentacle::OnInitialActivate | 0x007F16B0 GetSubDef<CKrakenTentacleDef> | `?GetSubDef@CDefClassBaseT@@QBE_NPAV?$CDefPointer@$$CBVCKrakenTentacleDef@@@@@Z` (stand-in class) | CKrakenTentacleDef.h (TRACK_PASS26, TYPENAME_INLINE) |

## Device (S2_SUBDEF's def-side move)
In each row the def side moves onto the shared headers:
- the local def class, the def-pointer struct, the local CDefClassBase or holder, and the same-TU stand-in body with its made-up FindDef / FindRef callee all go;
- the headers are engine/<T>.h, CThingBaseDef.h and CDefinitionManager.h;
- the visible noinline `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY` does the stand-in's job (the out slot does not escape).

What stays:
- The landed CThing / component models stay. Their +0x70 word takes CThing.h's member type, `CDefPointer<const CThingBaseDef>`, and the shared CDefPointer destructor is the landed hand release.
- 0x007F08B0 already took the TU's noinline generic body (CDefClassBase_GetSubDef.h, for GetSubDef<CSpecialEffectsDef>). Its stand-in class CDefClassBaseT is dropped and its counted def copy holds the shared CDefClassBase.

Every row's graded bytes are unchanged (LEAFEQ: the callee map line only). The header warnings of the kept local models are HEAD's (HDR_AS_HEAD, 0 gained).

## Copies (`logs/COPIES_BEFORE_AFTER.tsv`)
| home | callers | before | after |
|---|---|---|---|
| 0x0073DBE0 | 0x0073AF60, 0x0073AFC0 | stand-in-named copies only | pick-any, 182 B, 7cfe4ed9a435, IDENTICAL |
| 0x00778900 | 0x007786F0 | strong stand-in body (29 B) | 9386ec30277e, IDENTICAL |
| 0x007E1230 | 0x007E0E70 | strong stand-in body (25 B) | 2b5bdf16d58e, IDENTICAL |
| 0x007F16B0 | 0x007F08B0 | declared only | 0506812d3672, IDENTICAL |

- Every binder precedes its home in catalog order, so the link keeps the caller's copy. It is identical.
- The other COMDATs the objects gain are the shared CDefPointer / CDefClassBase inline members, each StatGetTypeName and its literal (pk_all: 0 NEQ gained).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (the 5 owners keep HEAD's local models: HDR_AS_HEAD) |
| self multi-address (3c) | 1,028 -> 1,028, 0 widened or new |
| residual census (3b) | 0 |
| regrade | 5 / 5 RELOCATION_MATCH with test PASS (strict leaf) |
| header equivalence (4b) | 21 includers of the 4 headers, only the 5 kit rows differ |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 / 1 OK (0x007F08B0's CIntelligentPointer vftable, as HEAD) |
| 6b | 0 clashes, 0 selection changes, no new self |
| leaf equality | LEAFEQ 5 / 5 |
| owner link (7b, with the 4 homes) | 0 LNK2005 lines on both sides |
| tracker | 4 moves == EXPECTED_MOVES; 0 addresses gain a spelling outside it |

## Landing
Independent of the other pending kits, S2_SPLIT26M included; the two kits share no file.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPLIT26D \
      "land: five def-holder rows call CDefClassBase::GetSubDef<T> by its PDB template spelling on the shared def headers, so four GetSubDef homes agree with the PDB names (PLAN3 kit S2_SPLIT26D)" \
      "PLAN3 N2 S2_SPLIT26D: 5 callee respells with identical pick-any copies (LEAFEQ 5 / 5), 4 add-only def-header opt-ins, 4 tracker moves to agree_pdb, 5 table replaces."
