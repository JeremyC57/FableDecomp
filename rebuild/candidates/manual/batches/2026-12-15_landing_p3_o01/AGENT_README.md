# Plan 3 kit o01: n08 F1, the two ground-navigator height queries call CThing::PeekWorldMap and the CWorldMap height functions retail calls

Staged and gated; nothing landed. The owner allowed this case on 2026-12-15 ("Allow, with proof": a `friend` the PDBs cannot show, where the
PDB proves the access letter and the retail call is shown, with a code comment saying so). It is n08 `FINDINGS.tsv` F1. This is an in-place
respell of two landed rows (`OWNERS.tsv`) plus a one-line-neutral access opt-in in `engine/CThing.h`. There is no new row. Three table lines
are deleted and the tracker makes three moves. Gated by `land_check.sh` on origin/FullDecomp (`logs/GATED_AT.txt`); a passing run ends with
`ADV_O01_GATES_PASS` (`logs/land_check.log`).

## Evidence (two sources per claim)
- **Retail bytes** (read from Fable.exe). 0x006CD9C0 is `mov eax,[esp+4] ; mov ecx,[ecx+4] ; push eax ; call 0x004C79E0 ; mov ecx,eax ;
  call 0x0063A300 ; ret 4`. 0x006CD9E0 is the same with `call 0x0063A390`.
- **0x004C79E0** is `?PeekWorldMap@CThing@@IBEABVCWorldMap@@XZ`, protected const (`I`, `B`). That spelling is in all three PDB name sets:
  Ego_r 0x004C9580, FableWin, and Ego_d (`egod_carved_names.tsv`). It is also the landed self. Ego_r orders GetWorldMap / PeekWorldMap /
  PeekPlayerManager, which matches retail 0x004C79D0 / 0x004C79E0 / 0x004C79F0.
- **0x0063A300 / 0x0063A390** are `?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z` / `?GetThemeSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z`.
  Both are landed selves. Ego_r and FableWin order them the same way, and both are 135 bytes in retail and in Ego_r.
- **The caller is not in the CThing family.** CGroundNavigatorExternalInterface derives from CNavigatorExternalInterface (RTTI, vftable
  0x0125EC9C), and `Creature` is its CThingCreatureBase* at +4. The protected call therefore needs friendship. MSVC PDBs carry no friend
  records (0 LF_FRIENDCLS in Ego_r's type stream), so this is the owner's "friend with proof" case.

## Changes (`FILES.tsv`, all `replace`)
| file | change |
|---|---|
| `include/engine/CThing.h` | The existing `friend class CGroundNavigatorExternalInterface;` (pass 32, row 0x006CDDF0) now also switches on with the new opt-in `FABLE_RETAIL_CTHING_FRIEND_CGROUNDNAVIGATOREXTERNALINTERFACE`. The proof is a trailing comment on the friend line. **The edit is line-neutral on purpose:** a first version added comment lines, and header equivalence caught 0x008F18C0, whose `fable_assert.h` inline bodies in CThing.h take `__LINE__`. |
| `src/.../..._GetTerrainHeightAt_006cd9c0.cpp` | Was `Creature->Lookup(v)->GetHeight()` on the row-local stand-ins CThingCreatureBase::Lookup / CTerrainResult::GetHeight. Now `Creature->PeekWorldMap().GetGroundSizeZAt(pos)` on the shared CThing / CWorldMap headers, with the 0x006A4DD0 opt-in set. The comment cites the proof. |
| `src/.../..._GetThemeHeightAt_006cd9e0.cpp` | The same, with `GetThemeSizeZAt`. `FABLE_RETAIL_CWORLDMAP_LINESEGMENT` declares that member (declarations only). |
| both tests | Were pasted copies of the stand-in text. Now `FABLE_TEST_LINK_SUBJECT` tests (the 0x006CDDF0 pattern) that link the row object and call the virtual non-virtually. Fixtures for PeekWorldMap and the CWorldMap member check `this`, the position reference and the call order over five heights. PassPatterns unchanged (`OK_006cd9c0`, `PASS_006cd9e0`). |

## Table and tracker
- `TABLE_CHANGES.tsv` holds three deletes of stand-in spellings whose only binders are these two rows (census cache, object truth):
  - `?Lookup@CThingCreatureBase@@...` at 0x004C79E0;
  - `?GetHeight@CTerrainResult@@QAEMXZ` at 0x0063A300;
  - `?GetHeight_0063a390@CTerrainResult@@QAEMXZ` at 0x0063A390.

  The PDB spellings already have their own table lines. **This changes `reloc_bindings.tsv` by 3 deleted lines.**
- Tracker: 0x004C79E0, 0x0063A300 and 0x0063A390 move split_fixable -> agree_pdb (`EXPECTED_MOVES.tsv`, `logs/tracker.txt`). That closes
  n08 F1's three addresses.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS (the rows now use shared headers only, so no HDR_AS_HEAD line is needed) |
| header equivalence (CThing.h, 5,627 includers via 86 headers) | only the two kit rows differ |
| rename equality 7c (`RENAME.tsv`) | OBJEQ_RENAME PASS for both: same bytes, the relocations renamed Lookup -> PeekWorldMap and GetHeight -> GetGroundSizeZAt / GetThemeSizeZAt |
| pk_all | 0 NEQ |
| vtgate2 | no vftable in either object |
| owner link 7b (definers 0x004C79E0, 0x0063A300, 0x0063A390) | 0 LNK2005 at HEAD and after |
| residual-binder census | 0 |
| tracker | 3 moves, as expected |

## Landing
This kit is independent of o02-o0n (disjoint files). The coordinator's lander takes it from `rebuild/candidates/manual/pending/2026-12-15_plan3`.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o01 \
      "land: the ground-navigator height queries call CThing::PeekWorldMap and the CWorldMap height functions retail calls (plan 3 kit o01)" \
      "n08 F1 under the owner's friend-with-proof rule: the PDB access letter and the retail call are cited at the friend line; bytes and relocations equal under the rename."
