# LF5_LDCACHE_1: CLocalDetailCacheMap::GetCachedObjectCount defines its PDB name instead of the shared T::Get stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_LDCACHE_1.tsv`, `logs/edits.patch`). Built at 180c77ca75. Gated at 180c77ca75: `KIT_LF5_LDCACHE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00BDDD90 `?GetCachedObjectCount@CLocalDetailCacheMap@@QAEJXZ` (was `?Get@T@@QAEHXZ`).

**Headers.** engine/CLocalDetailCacheMap.h: guarded add-only opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_GETCACHEDOBJECTCOUNT (declaration of the non-virtual member only; no layout change, no includer's text changes).

**Row.** 0x00BDDD90 `xor eax,eax ; ret` = `return 0;` (the count is compiled out of the retail build), MATCH.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (1).** group-1 collision: 0x00BDDD90 stops defining the made-up `?Get@T@@QAEHXZ` (136 definers) and defines its PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00bddd90 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CLocalDetailCacheMap::GetCachedObjectCount defines its PDB name instead of the shared T::Get stand-in, 1 rows, 1 tracker moves (LF3 kit LF5_LDCACHE_1)`
- Body: `CLocalDetailCacheMap::GetCachedObjectCount takes its PDB name through a declaration-only header opt-in and leaves the shared T::Get stand-in. Built at 180c77ca75: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
