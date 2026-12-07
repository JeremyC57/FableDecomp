# Agent DEF40 (2026-12-07): the def lane after DEF39 (worktree wt_DEF40)

## Status (runs/, land_scripted format; land_check pre run on each: PASS after the claim check, except vi)
| run | rows | what | state |
|---|---|---|---|
| runs/cl | 4 | the tree clear() selves 0x00579353 / 0x005F8890 (made-up `?OnKill@@` -> STLport `?clear@?$_Rb_tree@`) and their `_M_erase` callees 0x00578FA1 / 0x005F80F4 (made-up `?BuildTreeArray@@`), which the clear recipe binds | READY; relabel; 2 table adds |
| runs/ci | 1 | 0x005BFA8E ConfiscateAllItems onto the shared header (PDB self) | READY; relabel; 1 delete; HAND rewitness (after land) |
| runs/cp | 1 | 0x005BFB96 Copy onto the shared header (PDB self) + add-only `_MENUDISPLAYLISTS` in NInventory_CTCInventoryBase.h | READY (R40-1: one stand-in callee kept); 3 deletes |
| runs/ie5 | 1 | F39-2: 0x0057832D's primary slot is the virtual dtor (no `v00`), its ??_G = retail 0x0057A28B | READY (R40-4, narrow) |
| runs/vi | 1 | 0x005C1E30 `~vector<NInventory::CItem>` respell (the 0x005FA0E7 recipe) | HELD by T3 nf303 (R40-2); land_check rest PASS with REL=nf303 |
| held | | 0x0057A28B ??_G self (R40-3), 0x005FA018 + 0x005FA1BA, 0x005C1F42, full primary port, scopes 3-5 | HELD.tsv |

## Landing order
cl, ci, cp, ie5 (with ci landed before cp, cp's post shows four moves, not the three in its EXPECTED_MOVES.tsv: 0x005BFA44 moves with
the second of the pair; mutually independent otherwise: no shared row; only cp changes a header, under a macro no other row defines). vi after R40-2
(`--release-t3 nf303`). Relabels (cl, ci, vi; headerless) after `pre`. HAND_TABLE_CHANGES: ci's rewitness, after land. No T3_PULL (no run
retires a T3 line; vi would release nf303 only by ruling and the line stays for the binders). No DESCRIPTIVE_NAMES (PDB or STLport spellings).
No HEADER_REQUESTS.

## Moves (trkrun per run, and all five together: runs/EXPECTED_MOVES_ALL.tsv, 9 net)
cl 4 (two standin -> agree_std, two split_unknown -> agree_std), ci 1, cp 3, ie5 0, vi 0; ci + cp together add 0x005BFA44 split_fixable ->
agree_pdb (both rows stop emitting the stand-in GetAllNonEmptyInventoryItems spellings).

## Headers
- runs/cp: engine/NInventory_CTCInventoryBase.h, a new `#ifdef FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS` (MenuDisplayListItem /
  MenuDisplayListCategory typed as their Ego_r.pdb vector<long>; `#else` keeps the old line). Not in BRIEF_BEH48's set (the BEH lane's set is the
  action / sequence / CAIState / CThing / CWorld headers; DEF38 mg edited this one). hdrcheck2: default + all 54 tested macros =same (the 54 include the new MENUDISPLAYLISTS, which reads same because it is nested under
  `_CONFISCATED`; no non-same token at all); no BRIEF_BEH*.md names the header;
  preprocess compare of all 557 landed transitive includers (rows + tests): same x557. Base = the repo's header. CWorld.h / CThingManager.h untouched.

## Carrier census (gen/census.py)
- cl: 130 rows; carriers 0x00579842, 0x005F9452, 0x005F519F, every copy symeq-EQ to the new rows.
- vi: 173 rows; carriers 0x005BF9E3 / 0x00621A20 define different ~vector<NInventory::CItem> copies, already NEQ at HEAD (F40-1).
- ci / cp / ie5: non-template selves (no census); ie5's ??_G copy is EQ to retail by instruction compare (pk NOADDR until R40-3).

## Findings / recipe
- **F39-2 resolved:** 0x0057832D no longer needs `#pragma optimize("y", off)`: the ctor keeps retail's frame under plain
  `optimize("s", on)` (tested only that the pragma is now unnecessary; why the frame comes without it, e.g. DEF39's typed list member, is not proven), and the compiler-generated ??_G (pulled in by the virtual dtor in the vftable) is then frameless and equal to
  retail 0x0057A28B. Check whether a frame pragma is still needed after member types change; a stale `y off` frames every COMDAT in the TU.
- The clear recipe (MERASE_DECL_ONLY) references `_M_erase`: respell the `_M_erase` self in the same run, or the table add gives it a second spelling.
- Before deleting a binder line whose witness is ported, grep every landed source for the spelling: a made-up name kept by other rows needs a
  `rewitness` hand line (ci: ??1CItemVector, five other emitters), not a delete.
- A reinterpret_cast to a row-local stand-in type keeps one stand-in binding while the rest of a row moves onto the shared header, and
  strict headers still pass (when the stand-in type has no shared header).
- Check `T3_PORT_QUEUE.tsv` for every row before building a run: a "port (census)" line on a callee address holds a self-only respell (vi).
- A lone ??_G row for a class whose ctor and dtor are out of line elsewhere needs an inline construction to emit the vftable, and the inline
  ctor is itself a pick-any COMDAT (R40-3).
- rec.json `spellings` is a string (" || "-joined), not a list.

## Process disclosures
No git (the no-op shim only inside gen/trkrun.sh / trk.py's PATH; land_check ran without it). Writes only under $A. Every grade, compile,
gates, census, hdrcheck2 and land_check call waited while $S/LANDING_IN_PROGRESS existed (the BEH48 landing, 11:15-11:29; the scripts poll,
and the batches were started behind until-loops). Did not poll (all read-only, all run outside the landing window except the first): the clang -E
preprocess compares (during the landing; not a listed gate), the direct lcrest call for vi with REL=nf303, the vtmi calls on existing
objects, pk_all on the census objects, symeq and llvm-nm.
No pkill; no background job left running. Grade dirs, census objects and lc work dirs deleted at hand-back; x/ keeps small probes (p1, p2).
