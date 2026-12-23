# orphan_check.py: find every object that defines a name

Against FullDecomp a101a651fd (2026-12-23). `orphan_op.patch` applies with `git apply`; `new/` holds the full files.

## Why the five rows were missed

Not the operator filter. 0x004B2510, 0x004B3CE0, 0x004B4260 (unit 0x004B5500) and 0x009C4330, 0x009C4440 (unit 0x009C53A0) are thin rows: their source only
includes the unit's `.cpp`. `namers.py` follows headers, not `.cpp` files, so a thin row is no candidate unless its own comment names the class.

**Plain names have the same hole.** Checked with 4,000 random names that the symbol cache lists as defined (19,509 definitions):

| | unpatched | patched text rules alone |
|---|---|---|
| definitions missed | 2,428 | 12, all from cache entries older than a respelling |
| names with a miss | 305 | 8 |

2,423 of the misses are thin rows. For 2,404 of them the unit itself was a candidate and is compiled alike, so its copy was read under another address: the
gap was in the list more than in the check. 19 had no such cover (12 other flags, 7 unit not found either). A second hole: `tokens()` reads nothing from template
members (`??$?0...`, `??$?R...`), global operators of a class (`??M@YA...`) and C names, so these had no candidates at all.

## The patch

1. `namers.py`: also follows `#include` of a `.cpp`, through every step. `strongdef_check.py` uses the same file and gains the same rows.
2. `orphan_check.py`: a row whose symbol cache entry defines the name is always a candidate (one grep over the cache, 0.5 s).
3. For operators a current cache entry decides (it defines or references the name); the text filter is only for rows without one. This removes rows whose text
   defines some such operator but whose object does not use this one.
4. A `??` name that `tokens()` cannot read is narrowed by the class names in it. C names come from the cache only, and the log says so.
5. A thin row without a cache entry reads its unit's symbols if flags and toolset are the same. All 1,837 pairs with two current entries agree. This saves the compiles
   that item 1 would add.
6. `test_namers.py`: its reference follows thin rows too.

String literals and `?A0x` names keep the old rules.

## Test

`kit/tests/test_orphan_candidates.py` (gcc cpp, no compiler): the five rows, a thin row of a thin row, a name only the cache knows, a plain member, a template member, and
controls that must stay out. Patched: 4 of 4. Unpatched (`test_orphan_candidates.py KIT_DIR`): 0 of 4. `test_namers.py 8`: NAMERS_SAME.

## Cost

One process, warm preprocessor cache, private copies of the caches, busy machine. "Compiles" = objects not in the symbol cache.

| Name | Candidates before | after | Compiles before | after | Candidate step before | after |
|---|---|---|---|---|---|---|
| `??MCCharString@@QBE_NABV0@@Z` | 529 | 414 | 0 | 0 | 8 to 10 s | 8 to 10 s |
| `??8CCharString@@QBE_NABV0@@Z` | 20,475 | 957 | 45 | 40 | 18 s | 8 to 14 s |
| `??4CCharString@@QAEABV0@ABV0@@Z` | 35,029 | 36,450 | 405 | 399 | 3.0 s | 3.9 s |
| `?GetPos@CThing@@QBEABVC3DVector@@XZ` | 12,714 | 13,183 | 10 | 9 | 3.0 s | 3.8 s |
| `~vector<CCharString>` | 36,167 | 37,995 | 42 | 46 | 2.8 s | 3.6 s |
| `??$?0VCThingCreatureBase@@@?$CIntelligentPointer@...` | 0 | 29,952 | 0 | 71 | 0.7 s | 3.3 s |

An operator nobody asked for before is where item 3 pays: `operator==` took the unpatched tool 414 s (33,854 rows to preprocess), the patched one 27 s.

The real tool on `operator<`, whole run: 222 definers in 12.5 s before; 229 definers and 33 references in 11.4 s after, nothing compiled. The two beyond the 227 are 0x004B4A10 and 0x009C3530, thin rows
the cache did not hold yet. None of the rows that item 3 drops for `<` (165) and `==` (19,680) defines or references the operator by its newest cache entry.

## Limits

- Step 3d may now stop a kit on a landed object it passed before, for an operator also on one that only references it. The first runs can bring old cases to light.
- A C name in a row without a cache entry is still not found. 6,510 of 58,956 rows had no entry.
- Not run: a kit gate, `strongdef_check.py` with the new `namers.py`, removed-symbol mode on a real kit.
