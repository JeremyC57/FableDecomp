# runs/rsA -- 11 PRIORITY beh8 respells, no T3 line (agent BEH10, worktree wt_BEH10 = HEAD 77f31d56a1)

land_scripted run dir. **Landing order: header `HEADERS/engine/CAIStateGroup_VersusEnemyBase.h` (add-only opt-in, for 0x00962B80) first, then
this run.** RESULTS.tsv has old -> new per row; every new spelling is in Ego_r + FableWin (tools/pdbq.sh) at the retail vftable slot (RTTI)
cited in the row's `// Respell` line.

Rows:
- 0x0096C870 EatAtTable::InitStateGroup, 0x009174D0 Clean::InitStateGroup: `QAEXHH` stand-ins -> `MAEXABVCWorld@@AAVCThingAICreature@@@Z`
  (protected virtual, PDB parameter types; the vptr takes the first 4 pad bytes). objsec ALL_EQ.
- The six `?M@S@@QAEPAXXZ` rows (one made-up spelling at six addresses; the queue named three, the other three share it and are proven the same
  way): 0x00917AD0 CleanHouse::GetBuilding, 0x00946670 LightWorkCandle::GetBuilding, 0x00946650 LightHomeCandle::GetBuilding, 0x0096CB20
  EatAtHome::GetBuilding (`MBE`, const like EatAtTavern's landed 0x0096D260), 0x00919000 GazeAtHome::GetOwner, 0x00919020 GazeAtWork::GetOwner.
  Owner class = the vftable that first holds the address (Clean / EatAtTable slot 14 = _purecall; LightHomeCandle slot 14 = 0x00946650, its
  derived LightWorkCandle overrides with 0x00946670; the Gaze pair are siblings). All `MAEPAVCThingBuilding@@XZ` / `MBE...`. objsec ALL_EQ x6.
- 0x00970610 CreatureUseCoverBase::OnActivate (was `...CAIStateGroupCreatureUseCoverBaseMethods@@QAEXXZ`): the row now uses the header's landed
  `_VIRTUAL_MODEL` branch (declares OnActivate protected virtual), CAIStateGroupBase retail members (PBrain, GetWorld via `_GOTOBED_WORLD`) and
  fable_string.h's retail CCharString; the alias struct's inline helpers live in an access struct over the real class (no data, no virtuals).
  **Ruling 9:** HEAD's local CAnimFilterBase / CAnimFilterAnyGroup emitted short vftables with made-up v01 / v02 slots (GATE2 BAD in HEAD); the row
  now takes engine/CAnimFilterBase.h (+ `FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27`, retail's /Os 0x0041CCE4 ??_G) and engine/CAnimFilterAnyGroup.h:
  GATE2 OK. Leaf section (334 bytes + relocations) identical to HEAD's; the object gains / loses only those vftable and helper COMDATs.
- 0x0095B280 HoverHornetQueenTakeDamage::Update (was `...Methods@@QAEXXZ`): header's landed `_VIRTUAL_MODEL` (0x0095A3B0's macro set +
  `_GOTOBED_WORLD` + `_COMBATPERFORMACTION`); access struct for the inline accessors; the callee is now the PDB
  `?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z` (bound, witness 0x00924C70).
  Leaf section equal to HEAD's except that one relocation name. TABLE_CHANGES.tsv deletes the alias-struct stand-in's binding (witness 0x0095B280).
- 0x00962B80 VersusEnemyBase::OnReplace (was `..._Methods@@QAEXXZ`): header retail branch (0x0090141E's macro set) + **new add-only opt-in
  `FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONREPLACE`** (public virtual OnReplace, slot 10); the unused local CBaseIntelligentPointer stand-in
  dropped. objsec ALL_EQ.

## Gates
| gate | result |
|---|---|
| vland --recheck-landed new_payload.json, LANDVERIFY_STRICT_LEAF=1, non-strict headers | 9 RELOCATION_MATCH + 2 MATCH, test PASS x11; no RELOC_IDENTITY / RELOC_CONFLICT. WARN kinds: SHARED_HEADER_AVAILABLE (HEAD's kind; the six GetBuilding / GetOwner rows now name their real class locally, which has a flat engine header) and RELOC_NAME (0x0095B280's DragonRoar ctor label, unchanged); HEAD's GENERIC_STRUCT x6 gone |
| objsec / symsec HEAD v new | ALL_EQ x9; 0x00970610 / 0x0095B280 leaf sections equal (above) |
| pk_all --leaf=<new self> (PK_new.tsv) | 0 NEQ x11 |
| vtgate2 (every ??_7) | only 0x00970610 emits vftables: GATE2 OK |
| hdrcheck2 | CHANGED CAIStateGroup_VersusEnemyBase.h default=same, every macro =same; ppsub over its landed includers: differ=0 |
| tracker (tools/trksim.sh: shadow worktree + naming_status --dump-rec) | exactly the 11 moves in EXPECTED_MOVES.tsv (rtti_identified -> agree_pdb) |
| table | TABLE_CHANGES.tsv: 1 delete; apply_table --dry: misses 0, multi-target 22 -> 22 |
| land_check pre | screen passes; stops at the claim check (no BEH10 claim line). Holds by hand against the repo (tools/holds.py): no T3 line, live lock or open claim names any row. Stale by hand: orig/ == repo working tree for all 11 (no git) |

Unblocks (BEST AFTER, not authored here): CreatureAdvanceInCover 0x009033A4, CreatureTakeCover 0x009033E4, CreatureFindCover 0x009034B5
(slot 2; TakeCover / FindCover also slot 23 0x00970DF0 unlanded), EatAtHome 0x00902E99 (needs 0x0096C870 + 0x0096CB20), EatAtTavern 0x00902C83,
CleanWork 0x008FFF34, CleanHouse 0x008FFEF4 (also needs rsB's 0x008FDB67), LightWorkCandle 0x00902532 (slot 15 0x00946630 unlanded),
VersusRockTroll 0x00902E75, HoverHornetQueenTakeDamage 0x00902A0E.
Held out of this run: 0x00934920 MinionKidGroupTag::IsRunnable (respell objsec ALL_EQ, RELOCATION_MATCH PASS, but its object carries two
leaf-referenced NEQ copies, GetPBestThing_00935040 / FindMostRecentMessage, identical in HEAD: RN-W2B-1; source in held_src/).
0x00954B50 MazeTutorialBattleTeleport::IsRunnable not done (needs an IsRunnable opt-in on the quarantined MazeBase chain and a rewrite of the
row's MazeCombat / MazeThing stand-ins; nf437 family debt).
