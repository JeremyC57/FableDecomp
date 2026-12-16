# Plan 3 kit S2_12: second N2 range batch (S2_10..S2_12 owner rows): two binders take their callees' PDB const-reference spellings

Staged and gated; nothing landed. N2 round 14, range batch over the open lines of `kits/S2_10.tsv` .. `kits/S2_12.tsv` (owner rows 0x008DA610..0x0090FB60)
that close in one build round on the rows' existing models. Built with `naming_batch/respell_batch.py` (prep / build), gated by the shared kit gate.
- 2 landed rows change, both at or above 0x00840000. No header, catalog, label, test or descriptive change.
- `reloc_bindings.tsv`: 2 deletes (the pointer spellings, no binder left). `self_symbols.tsv`: no change (no self is respelt).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address. No other PLAN3 pending kit's FILES.tsv names these rows (0x0090F9C0 is in the
  landed advisor-work kit n06).
- Gated on origin/FullDecomp 8d3309cff2 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_12_GATES_PASS` (`logs/land_check.log`).

## The changes (Ego_r.pdb + FableWin.pdb spellings the selves and another landed binder already carry)
| target | binder row | was | now |
|---|---|---|---|
| 0x007FFEB0 CTCGatherPointBase::AddAsUser | 0x0090F9C0 CAIStateGroup_MinionSitOnSeatBase::IsRunnable | `?AddAsUser@CTCGatherPointBase@@QAE_NPAVCThing@@@Z` | `?AddAsUser@CTCGatherPointBase@@QAE_NABVCThing@@@Z` (0x0094B8B0 and the self bind it) |
| 0x0090C900 CThingFilter_IsValidGossipee::operator() | 0x0090E120 CMessageEventFilter_ThingSearchFilter<CThingFilter_IsValidGossipee>::operator() | `??RCThingFilter_IsValidGossipee@@QBE_NPAVCThingAICreature@@@Z` | `??RCThingFilter_IsValidGossipee@@QBE_NABVCThingAICreature@@@Z` (0x0090E2E0 and the self bind it) |

Each binder passes the same pointer as before (`*user`, `*creature` into a const reference), so bytes and relocations are unchanged (OBJEQ_RENAME, one map
line per row). Each edited row carries a `Name fix (PLAN3 S2_12 ...)` note.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings |
| tables | 2 deletes, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1027, kit 1027 |
| 3d (orphan census) | 2 symbols (the two pointer spellings), 13 candidate objects, 0 define or reference them |
| 3b (residual binders) | 0 |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | EQ 3, NOADDR 15, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 gained: 0 stopping, 0 listed, 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt, no selection change, 0 new selves |
| rename equality | OBJEQ_RENAME PASS 0x0090E120 / 0x0090F9C0 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 2 moves = EXPECTED_MOVES; 0 addresses gain a spelling outside it |

Tracker moves (2): 0x007FFEB0 split_fixable -> agree_pdb; 0x0090C900 split_fixable -> agree_pdb.

Multi-target before/after: 0x007FFEB0 2 -> 1, 0x0090C900 2 -> 1. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0. No-home pick-any copies: 0 stopping, 0 listed, 0 booked. Orphan census: 2 symbols, 13 candidate objects, 0 definers or referrers.

## T3
Fixes none (`grep -i` of T3_PORT_QUEUE.tsv for 0x007FFEB0 finds only nf311, whose unit is 0x007398B0 and which names 0x007FFEB0 as a binder of
another target; 0x0090C900 / 0x0090E120 / 0x0090F9C0 find nothing). Adds none.

Lines from these ranges not in this kit, looked at and left: 0x007137D0 (the PDB spelling nests CActionBase in CTCScriptedControl; needs a check
before a model change), 0x008D7CA0 (CModeSitBase into NCreatureMode also moves the CCountedPointer<CModeSitBase> spellings of 0x008AB9D0), 0x0090B160
(the LHNetworkLib namespace move also respells its own self), 0x009082D0 / 0x008E46D0 / 0x008E8BB0 (CThingCreatureBase& second parameter: header
port), 0x008EFA00 (S2_08's T3 line), and the header_test_first, dtor stand-in, E2 and B7 lines.

No S kit follows: no selection or GetDef / GetSubDef copy change.
