# agent NFB16 (2026-12-08): runs erase, pkctr, longfind

## Landing order
1. erase (9 rows; independent). Proposes pulling the stale T3 line nf374 0x0065B598; if it is kept, land the 8-row variant (runs/erase/README.md)

2. pkctr1 (4 rows; independent of erase), then the pkctr2+ binder sub-runs: pkctr2 first (its HAND rewitness), then pkctr3 and pkctr4 (independent of each other)

3. longfind1 (14 rows; independent of erase and pkctr)

## Count
| run | rows | self respells | binder ports | held | table deletes / adds |
|---|---|---|---|---|---|
| erase | 9 | 2 (0x004A9CB0, 0x004AC140) | 7 | 0 | 7 / 0 |
| pkctr1 | 4 | 4 (0x00C19250, 0x012120AC, 0x012120B4, 0x00C19660) | 0 | 0 | 2 / 2 |
| pkctr2 | 15 | 0 | 15 | 0 | 0 / 0 (1 HAND rewitness) |
| pkctr3 | 15 | 0 | 15 | 0 | 0 / 0 |
| pkctr4 | 15 | 0 | 15 | 1 (0x00C46860) | 0 / 0 |
| longfind1 | 14 | 14 (the F-NFB15-2 finds) | 0 | 0 | 0 / 0 |

## Header opt-ins
- erase: none added. It uses the existing stlport/fable_map.h macros FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (0x0065B598),
  FABLE_RETAIL_STLP_TREE_ERASE and FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE (0x006380C0).
- pkctr1: libpk/PKCTRList.h FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE (new, add-only). Existing opt-ins used: FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23,
  FABLE_RETAIL_CSTRING_BUILDERS, FABLE_RETAIL_CSTRING_ALLOCCOPY and FABLE_RETAIL_CSTRING_DEFAULT_CTOR.
- pkctr2, pkctr3, pkctr4: none added (HEADERS/ empty). They use the existing FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23.

## Rulings needed
- erase: none.
- pkctr1: none.
- pkctr3: none.
- longfind1: none. R-NFB16-2 (0x00C46860, from pkctr4) is filed.
- pkctr4: none for the 15; 0x00C46860 held (H-NFB16-1: a header-shape question on libpk/PKCTRList.h, not filed as a ruling).
- pkctr2: none (R-NFB16-1 stands: B's 0x00C2CC60 keeps the QAE spelling).

## pkctr (R-NFB13-1 family)
- Gates 1-2 pass: the 15 vtable slots agree, so no slot opt-in (runs/pkctr/evidence/VTABLE.tsv).
- Gate 3: census of 56 rows (runs/pkctr/evidence/CENSUS.tsv).
  - 46 QAE binders on local models are to port.
  - Not ported: B's 0x00C2CBD0 / 0x00C2CC60 / 0x00C2D030.
  - Already UAE through libpk/CSegmentFile.h: 0x00C2DBE0 / 0x00C2DFE0 / 0x00C2E030.
- pkctr1 (4 rows): the self 0x00C19250 -> ??1PKCTRRedblackTree@@UAE@XZ, its funclets, and ??_G 0x00C19660.
  - Header opt-in: libpk/PKCTRList.h FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE (ppid 266 includers same).
  - Lands before the binder sub-runs pkctr2+.
- pkctr2 (15 rows): binder ports to libpk/PKCTRRedblackTree.h; lands non-strict under R-NFB11-3 (strict-leaf grade identical HEAD v new).
  - HAND rewitness of ??1PKCTRRedblackTree@@QAE@XZ to B's 0x00C2CC60. F-NFB16-8: a pre-existing witness mismatch at 0x00C09380 (CSoundEventManager).
- pkctr3 (15 rows, after pkctr2): binder ports, same shape as pkctr2; non-strict under R-NFB11-3; no table line.
- pkctr4 (15 rows, after pkctr2): binder ports; non-strict under R-NFB11-3; no table line. Held: 0x00C46860 (HELD H-NFB16-1).
- pkctr family total: 45 of the 46 census binders ported; 0x00C19250 keeps the QAE spelling only through B's 0x00C2CC60 and the held 0x00C46860.

## longfind (F-NFB15-2)
- longfind1 (14 rows): every self respelt to its STLport member-template find. The identification is in runs/longfind1/evidence/IDENT.tsv:
  retail receiver offsets, the member in both PDBs, constness, and the spelling read from VC7.1. All strict MATCH; no table line.
  Existing macros only.
- longfind binders: 19 reloc_bindings lines from 18 binder rows still name made-up or non-template spellings (runs/longfind1/evidence/BINDERS.tsv,
  DEBT D-NFB16-4). None is B's, UNMATCHED or DEF61's.

- longfind2 (4 binder rows): a DRAFT, not handed back as ready (runs/longfind2/README.md). It stopped at the table-line census.
