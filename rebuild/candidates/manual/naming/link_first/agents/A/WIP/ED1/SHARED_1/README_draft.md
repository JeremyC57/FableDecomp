# E1_SHARED_1: 24 functions leave names they shared with other functions; eight take their PDB or STLport name

Built at BASE with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). Names, tests and small class models only: no function byte changes, no shared header changes, no compiler flag changes.

**Problem.** One name stood for several retail functions with different code (RS5 SHARED, "different code"). A call or a link by such a name can reach the wrong function.

| Old name | Addresses | Rows of this kit | Left with the name |
|---|---|---|---|
| `??_GCCharString@@QAEPAXI@Z` | 11 | 11 | none |
| `??_GCWideString@@QAEPAXI@Z` | 6 | 5 | 0x0040EC50, which 0x00E7FD50 calls by it |
| `CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedPoint>` (non-const) | 5 | 5 | none |
| `CThingFilter_HasBuildingAsHome::operator()` | 2 | 0x00982DB0 | 0x006A7F70 |
| `FindThingInList` | 2 | 0x0076D850 | none (0x0076D6F0 has its STLport name since a kit of account B) |
| `GFXToY` | 2 | 0x009E23F0 | 0x009E23A0, which 0x0085CBD0 calls by it |

**Rows with a proven name.** "Object" = the PDB object that holds the function; in retail the row stands among the functions of that object.

| Row | Name now | Evidence |
|---|---|---|
| 0x005ECFD0 | `CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointScripted>` | Ego_r, FableWin, Ego_d: tc_tavern_game.obj; compares with 6 = CAMERA_POINT_TYPE_SCRIPTED |
| 0x0087B7E0 | the same for `CTCCameraPointFixedDolly`, const | FableWin, Ego_d: cm_fixed_dolly.obj; 1 |
| 0x0087B9F0 | the same for `CTCCameraPointTrack`, const | FableWin, Ego_d: cm_camera_track.obj; 3 |
| 0x00850780 | the same for `CTCCameraPointFixedPoint`, const (it had the non-const name) | FableWin, Ego_d: cm_snap_to_point.obj; 0 |
| 0x00737160 | `CCombatAbilityData::GetDataType<CCombatAbilityBlockingData>` | FableWin, Ego_d: tc_combat.obj; it asks slot 3 (GetCombatAbilityDataType), not slot 28; 1 = COMBAT_ABILITY_DATA_BLOCK |
| 0x00982DB0 | `CThingFilter_IsCreatureType::operator()(const CThingCreatureBase&) const` | FableWin, Ego_d: ai_state_group_opinion_reaction_behaviours.obj |
| 0x009E23F0 | `GFYToX` | Ego_r, FableWin: lib_global_tools.obj, directly after GFXToY, as in retail (0x009E23A0, 0x009E23F0); it is the inverse of 0x009E23A0 |
| 0x0076D850 | `std::find` over `list<CIntelligentPointer<const CThing> >::const_iterator` | descriptive (STLport instance): calls the landed `std::__find` 0x0076D760 over the same iterator; FableWin's tc_enemy.obj has the same two finds |

**Rows with a generated link-only name (16).** Deleting destructors that call ~CCharString (11) or ~CWideString (5) on `this`. Nothing in Fable.exe refers to them (calls, jumps, absolute addresses searched), and every class whose first member is such a string compiles alike. They take `ScalarDeletingDestructor_<address>`, the form of GEN_G01. The local class
`CLandscapeBackgroundPatch` is gone from the twelve rows that had it; the parameter is `void*`.
FableWin's objects give candidates that could name some of them later (0x006F8FA0 pair<CCharString,float>, 0x0077E0A0 pair<CCharString,C3DVector>, 0x00A606F0 pair<const CWideString,CChecksumCacheFile::CEntry>, 0x004852D1 pair<const CWideString,bool>). That is one candidate by elimination, not proof, so it is not used here.

**Where this kit differs from the research patches (RS5).** The patches would have replaced three known names by generated ones:
- 0x009E23A0 keeps GFXToY and 0x009E23F0 is GFYToX (patches: GFXScaleByWidth_009e23a0, GFXScaleByHeight_009e23f0).
- 0x00737160 has a PDB name (patch: GetIfTypeOne_00737160), and 0x0076D850 the STLport name (patch: find_0076d850).
- 0x0040EC50 keeps the name its caller uses.
- 0x00850780 was not in the lists; its own name was wrong too.
- The patch for 0x00982DB0 would have added a local class that has a shared header; the row uses the header now.

**Class models.** 0x00850780, 0x0087B7E0 and 0x0087B9F0 use `engine/CTCCameraPointGeneralCase.h`, as the landed 0x0085A680. Their leaf classes have no shared header: each row declares its leaf with nothing but the type constant (new local classes `CTCCameraPointFixedDolly`, `CTCCameraPointTrack`; in 0x005ECFD0 `CTCCameraPointScripted`). 0x005ECFD0
keeps its small local base class, because the header has only the const overload. A non-const overload belongs in the header, which another editor holds.

Homes: 0x0076D850 and 0x00982DB0 go from strong to pick-any (home change, rule 3): one is a template instance, the other an inline member of a shared header, taken out of line by an address helper.
COPIES

**Tests.** The tests follow the new names. 18 run the row's own source now: the sixteen deleting destructors (0x0043F960, 0x004852D1, 0x005D8135 and 0x00A606F0 only printed PASS, the other twelve tested a copy of the function), 0x00737160 and 0x00982DB0. Four wrong bodies of 0x004133A0 were tried (flag test on any bit, on bit 1, return 0, no destructor call): none passes. The other six tests keep their models and checks.

**Counts.** RS5 SHARED: names S3, S5, S6, S13 and S17 stand for one address or none now, S16 closed. ENTRIES closed by these rows: ENTRIES_LINE

**Checks.** CHECKS

**Not checked, left out.** Whether other names of these classes are right. 0x008FCF30 (`T::Run`, RS5: Process) is CAIStateGroupBase::UpdateMain by the order of ai_state_group.obj in Ego_r and FableWin; it needs its caller and a header line and comes in a later kit. 0x00953890 (destructor of CCreatureAction_DragonBurninateInto) and 0x00C52A80 (readTsc of the GameCODA SDK) have better names than the
patches too and are left out.

## Landing
- Queue subject: `land: 24 functions leave names they shared with other functions (E1_SHARED_1)`
- Body: `Name-risk work, list RS5. Sixteen deleting destructors no longer carry the names of CCharString's and CWideString's, five GetPointType instances have their own types, and GFYToX, CThingFilter_IsCreatureType and one std::find have their real names. No function byte changes.`
