# runs/rsG -- 5 PRIORITY beh8 `??_G` respells (agent BEH10, worktree wt_BEH10 = HEAD 77f31d56a1)

land_scripted run dir, no header, no table change. Each free `__fastcall` stand-in
(`?CAIStateGroup_X_ScalarDeletingDestructor@@YIPAXPAXHI@Z`) becomes the landed 0x008FF8F2 (NF474) thin-row form: `// Leaf: ??_GCAIStateGroup_X@@UAEPAXI@Z`
+ `#include` of the landed row whose code stores the vptr; VC7.1 emits ??_G there as a pick-any COMDAT. Slot 0 of each retail vftable (RTTI).
- Included owner is the landed **Alloc** row (inline ctor stores the vptr), because each landed out-of-line ctor row's model declares no virtual
  destructor (its object emits no ??_G): 0x008FF932 BirdStartled <- Alloc 0x008FF90E, 0x008FF872 SmallBirdWander <- 0x008FF84E, 0x008FEBC5
  MinionSleep <- 0x00901F0D, 0x008FEDBF MinionGuardFollowPlayer <- 0x008FED9B, 0x008FF3FC MinionGuardHeardYellForHelp <- 0x008FF3D8.

## Gates
| gate | result |
|---|---|
| vland --recheck-landed new_payload.json, strict leaf, non-strict headers | RELOCATION_MATCH + test PASS x5; WARN STANDIN_LEAF only (the catalog name is `scalar_deleting_destructor`) |
| pk_all --leaf | 0 NEQ x5 |
| vtgate2 (every ??_7 the object emits: the owner TU's) | GATE2 OK x5 (0x008FEBC5: a NOTE on the CIntelligentPointer<CThing> ??_E copy, template helper) |
| tracker (trksim.sh) | exactly the 5 moves in EXPECTED_MOVES.tsv |
| land_check pre | screen OK, stops at the claim check; holds by hand: none; orig/ == repo |

Held out (sources in held_src/rsG/): 0x009011CA DeedReactionRootFromSleep, 0x008FF9D6 MeleeCombatNearbyAttackWhenVeryClose, 0x00902352
MeleeCombatNearby, 0x00900B93 MinionReactToCrimeFromSleep: RELOCATION_MATCH but RELOC_CONFLICT (the ??_G calls the intermediate base dtor, which the
owner model spells `??1CAIStateGroupBase@@UAE@XZ`: they need the three `??1` queue lines 0x008FE394 / 0x008FD8D7 / 0x008FE094 first);
0x008FF29F MinionSitAtWork / 0x008FF2FE MinionSitAtSchool: RELOCATION_MATCH only with `#pragma optimize("s")`, and ruling 9 BAD (the landed ctor
row's ??_7 is one slot short: RETAIL_LONGER); Hover x4 (0x00900C19 / 0x00900D06 / 0x00900C54 / 0x00900D41): DIFFER(30v34) through their ctor rows;
0x009032E0 JackOfBladesStage3: no landed TU stores its vptr (its Alloc 0x009032BC is held).
