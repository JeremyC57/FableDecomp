# Plan 3 kit S2_CTOOLS: NCameraModes::CTools::GetIntersectionWithWorldMap and GetLandscapePointIntersectionFromTo take their PDB names on the shared header

Staged and gated; nothing landed. PLAN3 N2 item: NCameraModes::CTools. One add-only opt-in declares the private const
GetIntersectionWithWorldMap; 0x008751D0 and 0x00875550 are ported together, because the callback type is part of the mangled name.
- 1 shared header changes: `engine/NCameraModes_CTools.h`, opt-in `FABLE_RETAIL_NCAMERAMODES_CTOOLS_WORLDMAPINTERSECTION` (4b: 174
  includers of 4 headers, the 3 that differ are kit rows).
- 3 landed rows change, all at or above 0x00840000. Two are renamed from the global `CTools` module to NCameraModes::CTools (S2_CTOOLS-3).
- 2 new selves (6b: 6 candidate objects, 2 landed compiled, 0 define the self). `reloc_bindings.tsv`: 1 delete, 1 replace.
- 3 tracker moves, split_fixable -> agree_pdb: 0x00874F80, 0x008751D0, 0x00875550.
- 0x00877160 (the CTools constructor, binder 0x0069AE80) is N1's and is not touched. No K02 / K02b / n13 / N1 row or address.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_CTOOLS_GATES_PASS`.

| row | was | now | proof |
|---|---|---|---|
| 0x008751D0 | `?GetIntersectionWithWorldMap@CTools@@QAE_NABVC3DVector@@0PAV2@1_NP6I_NPAVCWorldMap@@PBV2@42@Z@Z` on a row-local CTools / owner / world models | Ego_r 0x0085B9B0 + FableWin 0x029C25D0 `?GetIntersectionWithWorldMap@CTools@NCameraModes@@ABE_NABVC3DVector@@0AAV3@1_NP6I_NABVCWorldMap@@002@Z@Z` (private const, references), reaching the map through CTOOLS_WORLD's `GetWorld().PeekWorldMap()` (the define set of 0x00877720) | LEAFEQ 713 bytes |
| 0x00875550 | `?GetLandscapePointIntersectionFromTo@CTools@@QAE_NABVC3DVector@@0AAV2@1_N@Z`, binding `?GetIntersectionWithWorldMap@CTools@@QAE_NPBV..002@Z@Z` and `?IsLandscapeToBlockCameraBetween@@YI_NPAVCWorldMap@@PBVC3DVector@@1_N@Z` | Ego_r 0x0085BD90 + FableWin 0x029C29F0 `?GetLandscapePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z` (the existing LANDSCAPEFROMTO opt-in), binding the PDB names of 0x008751D0 and 0x00874F80 | LEAFEQ 197 bytes, map 3 lines |
| 0x008754A0 GetThemePointIntersectionFromTo | already PDB-spelled on a row-local NCameraModes::CTools model | the shared header | OBJEQ_RENAME, 0 map lines |

Tables: TABLE_CHANGES deletes the pointer-form 0x008751D0 spelling (the PDB name is bound there, witness 0x008754A0) and replaces the
global IsLandscapeToBlockCameraBetween spelling at 0x00874F80 (census: 0x00875550 was the only binder of both). SELF_SYMBOLS 2,
RENAMED 2, RESIDUAL_OK 4 (comment-only text hits). OWNER_DEFINERS: 0x00877840 and 0x008DB810 (bind the new 0x00875550 self), 0x00874F80.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (the three owners lose their row-local models) |
| residual census | 0 |
| regrade | 3 / 3 with test PASS (strict headers + strict leaf) |
| header equivalence (4b) | 174 includers, 3 differ, all kit rows |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| 6b + new-self check | 0 clashes; 2 new selves, 6 candidates, 0 define a copy |
| rename / leaf equality | OBJEQ_RENAME 1 / 1, LEAFEQ 2 / 2 |
| owner link (7b) | 0 LNK2005 |
| tracker | 3 moves == EXPECTED_MOVES |

## Findings (`FINDINGS.tsv`)
- S2_CTOOLS-1: the callback type decoding (backreferences 0 / 2).
- S2_CTOOLS-2: the guarded global forward declaration.
- S2_CTOOLS-3: the two rows' module / file names.
- S2_CTOOLS-4: 0x008754A0 joins the header.
- S2_CTOOLS-5: the made-up inline helpers Dot / HigherOf stay.
- S2_CTOOLS-6: 0x00877160 left to N1.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CTOOLS \
      "land: NCameraModes::CTools::GetIntersectionWithWorldMap and GetLandscapePointIntersectionFromTo take their PDB names on the shared header (PLAN3 kit S2_CTOOLS)" \
      "PLAN3 N2 S2_CTOOLS: 1 header opt-in, 3 ports (LEAFEQ 2, OBJEQ 1), 2 new selves, 3 tracker moves to agree_pdb, 1 table delete + 1 replace, 2 row renames."
