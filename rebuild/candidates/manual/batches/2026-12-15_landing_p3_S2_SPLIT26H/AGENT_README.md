# Plan 3 kit S2_SPLIT26H: CTCDrunkenness and CTCDRumble call GetSubDef<T> by its PDB name on two new def headers, and CTCDRumble::OnInitialActivate takes its PDB virtual self

Staged and gated; nothing landed. N2 round 10, work item 2: the split26 homes whose def class had no shared header, 0x007BB920 (CDrunkennessDef) and 0x007F1EE0 (CRumbleDef).
- 2 landed rows change (sources only; the tests are standalone copies and unchanged): 0x007BB800 and 0x007F1930. They are split26 binders below 0x00840000, assigned to N2.
- 2 new shared headers: engine/CDrunkennessDef.h and engine/CRumbleDef.h (FINDINGS -1). Neither has another includer.
- Tables:
  - self_symbols: 1 replaced, 0x007F1930.
  - reloc_bindings: 2 `replace` lines. Each stand-in becomes the PDB template spelling at the same target and witness.
  - No descriptive_names change.
- 2 tracker moves:
  - 0x007BB920 split_fixable -> agree_pdb;
  - 0x007F1930 agree_unverified -> agree_pdb.
- 0x007F1EE0 stays split_fixable: its other binder 0x007F1B70 needs a full port (FINDINGS -3).
- No excl10 address (26 lines), no N1 / K02 / K02b / n13 row, and no TWO_HOMES_TRIAGE symbol.
- T3: `nf303 0x007BB920 port (census)` is fixed. `nf303 0x007F1EE0` stays open, with 0x007F1B70 left.
- Gated on origin/FullDecomp 21950c1f7a (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SPLIT26H_GATES_PASS`.

## Respells
| row | what | was | now | evidence |
|---|---|---|---|---|
| 0x007F1930 self | CTCDRumble::OnInitialActivate | `?OnInitialActivate@CTCDRumble@@QAEXXZ` | `?OnInitialActivate@CTCDRumble@@UAEXXZ` | Ego_r release tcd_rumble.obj (391 B); ??_7CTCDRumble@@6B@ 0x012408BC slot 6 = 0x007F1930 (the CTCBase OnInitialActivate slot) |
| 0x007F1930 callee | 0x007F1EE0 | `?GetSubDef@CThingBaseDef@@QBE_NPAV?$CDefPointer@$$CBVCRumbleDef@@@@@Z` (same-TU stand-in body over FindSubDef) | `??$GetSubDef@VCRumbleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCRumbleDef@@@@@Z` | the home's Ego_r / FableWin name set and landed Leaf; RELOCATION_MATCH on 0x007F1EE0 |
| 0x007BB800 callee | 0x007BB920 | `?GetSubDef@CDefClassBase@@QAE_NPAUCDrunkennessDefPointer@@@Z` (same-TU stand-in body over FindDef) | `??$GetSubDef@VCDrunkennessDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCDrunkennessDef@@@@@Z` | the same, on 0x007BB920 |

The old self has no other binder: the census column is `self` only, and no table line names it. 6b read the new self, and no candidate object defines it.

## Device
- S2_SUBDEF's def-side move, as in S2_SPLIT26D: the local def classes, def-pointer models, local CDefClassBase / CThingBaseDef and the same-TU stand-in bodies with their made-up callees all go.
- Their replacements are engine/CDrunkennessDef.h / CRumbleDef.h, CThingBaseDef.h and CDefinitionManager.h. The visible noinline `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY` does the stand-in's job.
- 0x007F1930's `PDef = def` is the shared CDefPointer::operator=, and its local CTCDRumble declares OnInitialActivate virtual in place.
- 0x007BB800's local CThing takes CThing.h's spelling: the `PBaseDef` member and the `GetPBaseDef` by-value getter (was the made-up `GetDef`; FINDINGS -2).
- The other landed local models stay (HDR_AS_HEAD, 0 gained). The graded bytes are unchanged: LEAFEQ 2 / 2.
- Leaf lines completed: 0x007BB800 (`??0CTCDrunkenness`) and 0x007F1930 (`OnInitialActivate`).

## The new headers (FINDINGS -1)
`gen_class_headers.py --classes CDrunkennessDef CRumbleDef` only re-emits the quarantined flat pad models, which have no CSubDefClassBase base, so GetSubDef<T> cannot take them. So, as the earlier def headers did (wfh4 WH4B-DEFS: CCarryingDef.h, CSkeletalMorphDef.h, CCreatureModeDef.h), each is a retail header beside the quarantined one. Its source is the Ego_r layout (struct_layouts_egor.tsv) at the retail offsets: the packed 0x25-byte def base and 12-byte STLport maps.
- **CDrunkennessDef:** DrunkennessThresholdMult +0x28 (the binder reads `[def+28h]`); sizeof 0x2C.
- **CRumbleDef:** QuakeIntensities +0x28 and QuakeDurations +0x34. These are opaque 12-byte maps with their std::map types in comments, read there by 0x007F1B70. sizeof 0x40, which is retail GetSizeofClass 64; that size is what quarantined the Ego_r pad model (72).

Each header carries a TYPENAME_INLINE opt-in, from FableWin.pdb `?StatGetTypeName@<T>@@SI?AVCCharString@@XZ`: a 47 B body in debug tc_drunkenness.obj / tcd_rumble.obj, with no Ego_r or Fable.exe copy, so it is inline.

The quarantine headers and engine/INDEX.tsv are untouched.

## Copies (`logs/COPIES_BEFORE_AFTER.tsv`)
| home | caller | before | after |
|---|---|---|---|
| 0x007BB920 GetSubDef<CDrunkennessDef> | 0x007BB800 | strong stand-in body only (25 B) | pick-any 182 B f973b579796c, IDENTICAL to the home |
| 0x007F1EE0 GetSubDef<CRumbleDef> | 0x007F1930 | strong stand-in body only (29 B) | pick-any 182 B aa41bc7b0df6, IDENTICAL to the home |

The objects' other gained or changed COMDATs are unhomed shared inline members (pk_all: 0 NEQ, 43 NOADDR):
- the shared CDefPointer members;
- StatGetTypeName and its literal;
- `?GetPBaseDef@CThing`;
- `??1CDefPointer<const CRumbleDef>`, which goes from the row-local 24 B body to the shared header's 27 B form (c648031a7315, as every shared CDefPointer destructor).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (HDR_AS_HEAD: both rows keep landed local models) |
| self multi-address (3c) | 1,028 -> 1,028, 0 widened or new; 1 respelt self, 0 descriptive lines on an old spelling |
| residual census (3b) | 0 |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict leaf) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 / 1 OK |
| 6b | 0 clashes, 0 selection changes; 1 new self, defined by no candidate object |
| leaf equality | LEAFEQ 2 / 2 |
| owner link (7b, with the 2 homes) | 0 LNK2005 lines on both sides |
| tracker | 2 moves == EXPECTED_MOVES; 0 addresses gain a spelling outside it |

## Landing
Independent of the other pending kits. It shares no file with S2_SPLIT26M or S2_SPLIT26D.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPLIT26H \
      "land: CTCDrunkenness and CTCDRumble call GetSubDef<T> by its PDB name on two new def headers, and CTCDRumble::OnInitialActivate takes its PDB virtual self (PLAN3 kit S2_SPLIT26H)" \
      "PLAN3 N2 S2_SPLIT26H: 1 self and 2 callee respells with identical pick-any copies (LEAFEQ 2 / 2), 2 new def headers, 2 tracker moves to agree_pdb, 2 table replaces."
