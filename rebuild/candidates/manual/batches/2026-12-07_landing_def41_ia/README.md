# Landing DEF41 (2026-12-07): the CItemVector / CCategory operator= ports (ia), the CHeroAbilityDef vector operator= (va), DeleteData (vb)

Landing order ia, va, vb (8 rows). DEF41's fourth run, vg, is held (R41-1).

| record | rows | kind |
|---|---|---|
| this (ia) | 0x005C1F42 `vector<NInventory::CItem>::operator=` on fable_containers.h, from the made-up `??4CItemVector@@` to the Ego_r + FableWin STLport spelling; 0x006255B0 `CCategory::operator=` on CCategory.h; 0x005BFB96 drops its R40-1 stand-in; 0x00625820 to the STLport `__copy<CCategory*>`; T3 nf374 (0x006255B0) retired; 7 deletes, 3 adds; relabel | port |
| `..._def41_va` | 0x005FA1BA `vector<pair<long,CDefPointer<const CHeroAbilityDef>>>::operator=` (Ego_r + FableWin); 0x005FA018 to STLport `_M_clear`, which removes 0x005F9A7D's last made-up `__destroy_aux` binder; 0x005F9A3C to the member template `_M_allocate_and_copy`, which the operator= port would otherwise have given a second spelling; 3 deletes, 2 adds; relabel | port |
| `..._def41_vb` | 0x005C281C (nf303's "CTCMapwho OnDie row") to `CCountedPointer<vector<NInventory::CItem>>::DeleteData` (Ego_r + FableWin; the spelling the table already binds there); 1 delete; relabel | respell |

All eight rows are full ports: strict headers + strict leaf, RELOCATION_MATCH, no header change.

## Rulings
1. **R41-1, vg held, no re-key:** vg respells 0x005C1F03, which nf303 keys, to FableWin's `??_G` of `vector<NInventory::CItem>`. Once that
   self lands, 0x005BF9E3's landed object, whose pick-any `??_G` copy is NOADDR at HEAD, reads NEQ at 0x005C1F03 (F41-2). A run may not make
   another landed row's object newly NEQ. 0x005BF9E3's TU is the same cause as F40-1 and F41-1 and must be fixed first (`PRIORITY def42`).
   nf303 stays keyed at 0x005C1F03 until vg can land clean. The held run is `$S/w23/agentDEF41/runs/vg`.

## Coordinator checks
No header changed. land_check pre PASS x3 after the coordinator retired nf374's line by exact content; land 4 + 3 + 1, 0 held. pk 0 NEQ:
0x005C1F42 goes from 1 NEQ to 0. Witness OK on all three. No derived lines.

Tracker: exactly the 9 expected moves without vg (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 6 to agree_std.
- 0x005C1F42 / 0x006255B0 / 0x005C281C to agree_pdb.
- 0x005FA1BA to split_fixable.

agree_pdb is now 33,945; agree_std is 5,527.

## Open (`PRIORITY def42`)
- The BEH lane's mem_fun1_t / bind2nd request.
- 0x005BF9E3's TU (F40-1 / F41-1 / F41-2), then vg.
- The five `??1CItemVector` emitters (0x005BFA69 first).
- DEF41's other NAME_FIXES.
- The nf308 primary bases.
- The narrow rows' full header ports.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
- 0x0057A28B (R40-3).
