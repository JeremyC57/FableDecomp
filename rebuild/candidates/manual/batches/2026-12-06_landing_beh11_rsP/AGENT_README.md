# runs/rsP -- the three rs1 R522-7 rows ported onto shared headers, + the two Allocs repointed (agent BEH11, worktree wt_BEH11 = HEAD 000d368a5e)

land_scripted run dir. **Landing order: the three NEW headers in `HEADERS/engine/` first** (CAIStateGroup_GameMaster.h,
CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h, CAIStateGroup_MinionSitAtHome.h), then this run. It closes the three T3 lines
`beh9rs1-R522-7` (T3_CLOSED.tsv, the lines verbatim): release tag `beh9rs1-R522-7` for all five rows' holds stage (the three method rows are the
T3 addresses; the two Allocs are not named by any T3 line).

Finding (brief item 1 "check first"): none of the three classes had an engine header; the landed Allocs 0x00902E3B / 0x009021F9 declared their
class in the row on the base header, and no GameMaster model existed beyond row-local pad structs. So each port is a NEW header (hdrcheck2: NEW;
no existing includer to preprocess). The Podium / SitAtHome headers carry the Alloc rows' class text verbatim (same macro set), and the Allocs
are repointed to them in this run, so none of the rows in this run keeps a local class where a header now exists. Other landed rows still
declare these classes locally (census in NOTES.md; SHARED_HEADER_AVAILABLE debt from now on, and any later respell of them is a port).

| row | orig/ -> rows/ | kind |
|---|---|---|
| 0x0094C7B0 GameMaster::OnActivate | row-local pad structs D / A / CAIStateGroup_GameMaster (with the rs1 vptr) dropped; class from new CAIStateGroup_GameMaster.h (on GoToPub.h retail branch, Ego_r members +0xA8 / +0xAC, the 16-slot model: 8 overrides / new virtuals, all Ego_r + FableWin); body `WasAllowedToFollowPlayer = GetCreature().IsAllowedToFollowHero();` through existing opt-ins (CAIStateGroupBase / CAIBrain `_GETCREATURE`, CThingAICreature `_IS_ALLOWED_TO_FOLLOW`) | **port** |
| 0x0096F490 PodiumEmoteNeutral::InitLeaf | row-local pad struct (with the rs1 vptr) dropped; class from new header; `TriggerTime = -1.0f` (Ego_r +0x44) | **port** |
| 0x00938ED0 MinionSitAtHome::IsStateGroupStillValid | row-local CWorld / CAIStateGroupBase (made-up `virtual void v00()`) / pad class dropped; class from new header, GetWorld via `_GOTOBED_WORLD`, CWorld::GetFrame from engine/CWorld.h; body token-identical but `f3c` -> `FrameToStopSitting`. One attempt: matched | **port** |
| 0x00902E3B PodiumEmoteNeutral::Alloc | the in-row class declaration replaced by `#include` of the new header (text moved verbatim); comments | **port (repoint; objsec ALL_EQ)** |
| 0x009021F9 MinionSitAtHome::Alloc | as above, CAIStateGroup_MinionSitAtHome.h | **port (repoint; objsec ALL_EQ)** |

No name changes: SELF_SYMBOLS = HEAD's selfs, RESULTS old == new (ACCEPT; land_scripted nf568 lands ACCEPT rows and checks each graded symbol
is the run's new one, which here is HEAD's: a source-only re-land), EXPECTED_MOVES empty, no TABLE_CHANGES, no RENAME_MAP. `--release-t3 beh9rs1-R522-7`:
each of the three addresses has that one line as its only T3 mention.

## Gates
| gate | result |
|---|---|
| vland --recheck-landed new_payload.json, LANDVERIFY_STRICT_HEADERS=1 + STRICT_LEAF=1 (logs/vland_new.log) | 0x0094C7B0 / 0x0096F490 MATCH, the other three RELOCATION_MATCH; test PASS x5; no RELOC_IDENTITY / RELOC_CONFLICT (grep count 0) |
| objsec HEAD v new (cl, same flags) | ALL_EQ: 0x0096F490, 0x00938ED0, 0x00902E3B, 0x009021F9. 0x0094C7B0: leaf section identical (symsec sha ce0240613d6c, 21 bytes, no relocations); the object gains three NOADDR inline COMDATs (CThingAICreature::IsAllowedToFollowHero, CAIBrain::GetCreature, CAIStateGroupBase::GetCreature), pk NOADDR pickany, not reached |
| relocation symbols | identical to HEAD's per leaf (objsec / symsec include relocations) |
| pk_all --leaf=<self> (PK_new.tsv) | 0 NEQ x5 (HEAD 0 NEQ x5) |
| vtgate2 (every ??_7) | the two Allocs emit vftables: GATE2 OK both; the method rows emit no ??_7 and no v00 symbol |
| hdrcheck2 | NEW x3 |
| tracker (trksim) | 0 moves (EXPECTED_MOVES.tsv empty, as written before the run) |
| land_check pre | screen OK; stops at the claim check (no BEH11 claim). Holds by hand: the only hits are the three `beh9rs1-R522-7` lines this run closes. Stale by hand: orig/ == repo working tree x5; the base headers GoToPub / MinionSitOnSeatBase / MinionBehaviourCrowdBase unchanged at the repo |

Unblocks: GameMaster Alloc 0x009025C7 can now be authored on CAIStateGroup_GameMaster.h (ctor form by R1; not done here).

Also checked: no landed row `#include`s any row of this run (land_scripted's includer re-grade has nothing to do); the worktree's rebuild/include
is identical to the repo's (diff -rq clean after DEF8's landing).
