# runs/rsB -- 5 PRIORITY beh8 free-function stand-in respells that ARE their own T3 port (agent BEH10, worktree wt_BEH10 = HEAD 77f31d56a1)

land_scripted run dir. **Landing order: header `HEADERS/engine/CAIStateGroup_MinionKidGroupTag.h` (add-only opt-in, for 0x009340F0) first,
then this run; whether `--release-t3 nf324` applies is RULINGS_NEEDED #4.** Every T3_PORT_QUEUE mention of each row is an nf324 line with the
row's own address in the address column. What the rows answer: 0x00917110 (nf324 `this` typed as another class: answered, the member is on its own
class), 0x00902134 (local class already declares it: answered), 0x009340F0 (new source failed clang: answered, via the header opt-in). Not
answered as worded: 0x008FDB67 and 0x009425E0 (nf324: the engine header has no polymorphic model): these rows use row-local classes, not the header.

Rows (old free-function stand-in -> PDB member spelling at the retail vftable slot, RTTI):
- 0x00917110 `?IsRunnable@CAIStateGroup_ThrowLogsOnFire@@UAE_NXZ` (vftable 0x012899C4 slot 11; Ego_r + FableWin). The callees subA / subB are
  the landed rows 0x00917050 / 0x009170B0, now called by their own Leaf spellings `?GetPNearestFreeLogPile@` / `?GetPNearestBonfire@
  CAIStateGroup_ThrowLogsOnFire@@ABEPAVCThingObject@@XZ` (Ego_r + FableWin, private const); TABLE_CHANGES.tsv deletes the two subA / subB lines
  (witness 0x00917110, no other user).
- 0x008FDB67 `?AllowPriorityOverlap@CAIStateGroup_CleanHouse@@UAE_NXZ` (0x01289A9C slot 4; **FableWin only: one PDB**).
- 0x009340F0 `?OnReplace@CAIStateGroup_MinionKidGroupTag@@UAEXXZ` (0x0128B35C slot 10; Ego_r + FableWin): the header's retail branch +
  **new add-only opt-in `FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_ONREPLACE`** (public virtual OnReplace).
- 0x009425E0 `?InitStateGroup@CAIStateGroup_WorkAtSchool@@MAEXABVCWorld@@AAVCThingAICreature@@@Z` (0x0128BC08 slot 13; Ego_r + FableWin).
- 0x00902134 `?GetPOwnerObject@CAIStateGroup_MinionSitOnSeat@@MAE_NPAPAVCThing@@@Z` (0x0128CFBC slot 16; Ego_r + FableWin).

## Gates
| gate | result |
|---|---|
| objsec HEAD v new (self rename; 0x00917110 also subA / subB -> the landed helper spellings) | ALL_EQ x5 |
| vland --recheck-landed new_payload.json, LANDVERIFY_STRICT_LEAF=1, non-strict headers | 2 RELOCATION_MATCH + 3 MATCH, test PASS x5; WARN kind SHARED_HEADER_AVAILABLE only (HEAD's kind: the rows now name their real class locally); no RELOC_IDENTITY / RELOC_CONFLICT |
| pk_all --leaf=<new self> | 0 NEQ x5 |
| vtgate2 | no row object emits a vftable |
| hdrcheck2 | CHANGED CAIStateGroup_MinionKidGroupTag.h default=same, every macro =same; ppsub over its landed includers: differ=0 |
| tracker (tools/trksim.sh) | exactly the 5 moves in EXPECTED_MOVES.tsv (rtti_identified -> agree_pdb) |
| table | 2 deletes; apply_table --dry: misses 0, multi-target 22 -> 22 |
| land_check pre | screen passes, stops at the claim check. Holds by hand against the repo: nf324 names all 5 (own-port lines, above); no lock / claim. Stale by hand: orig/ == repo for all 5 |

Unblocks (BEST AFTER, not authored here): ThrowLogsOnFire 0x008FFE58, CleanHouse 0x008FFEF4 (also rsA's 0x00917AD0), MinionSitOnSeat
0x00902D71 / MinionSitOutside 0x00902D95, WorkAtSchool 0x00902466 / TellStory 0x0090248A (both also need 0x009429C0: held), MinionKidGroupTag
0x00901FFD (also needs 0x00934100: held).
