# runs/uTP (agent BEH31, 2026-12-06): T3 nf437's last row 0x0089B780 onto the shared headers, with 0x00661EA0 respelt -- READY (stands on HEAD alone)

Worktree HEAD 1447a89755. Closes T3 nf437 (the other six rows landed under landing_beh24_u4C9030 and landing_beh30_uMZ / uNF).

| address | self (old -> new) | grade (overlay = HEADERS/) |
|---|---|---|
| 0x0089B780 | `?EntityTeleportToPosition@CGameScriptInterface@@UBEXABVCScriptThing@@ABVC3DVector@@M_N2@Z` (unchanged) | RELOCATION_MATCH PASS, strict headers + strict leaf, /GS (HEAD test; first full compile EQ 943 after the slot fix below) |
| 0x00661EA0 | `?CThing_SetAsGameStatePersisted@@YIXPAVCThing@@H_N@Z` (free stand-in) -> `?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z` | MATCH PASS, strict (new test, registered PassPattern `PERSIST_OK` kept; HEAD's test called the free stand-in) |

0x00661EA0: Ego_r.pdb 0x0053CCF0 / FableWin.pdb 0x01DA3300 ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z. Ego_r function order IsInMelee /
SetUpdateMovementVectorThisFrame / GetCombatManager const / GetCombatManager (0x0053CCD0 / CCF0 / CD10 / CD20) = retail 0x00661E80 / 0x00661EA0 / 0x00661EC0 /
0x00661ED0 (same 0x30 gap to GetCombatManager); Ego_r's layout has UpdateMovementVectorThisFrame at bit 1 of +0x15D, the bit the body rewrites. relabel.tsv
moves the catalog name off `CThing::SetAsGameStatePersisted` (the strict grade shows the expected RELOC_NAME warning on that stale label until it applies).

0x0089B780: the row-local CThing_Retail / CThing / CScriptThing / CWorld / CWorldMap / CGameScriptInterface / CGameEvent / component models and the nf437
FABLE_FORCEINLINE helpers (FindTC / FindTCPick / GetTC) replaced by engine/CThing.h GetTC expanded (four lookups: TCI_NAVIGATION 7, TCI_PERCEIVE_THING 52,
TCI_CREATURE_GENERATOR 61, TCI_CARRYING 70), CThingCreatureBase.h (the 0x00890C80 FABLE_RETAIL_CTHING_ORIGINAL_VTABLE form: `GetTypeFlags() & 8`, slot 77
IsPlayerCharacter), CWorld.h (GetWorldMap slot 12, DisplayMiniMapOnRegionLoad +0x12F, GetGameCamera + CAIGameCameraBase slot 9 GetCameraManager,
HandleMoveHeroToRegionGameEvent), CWorldMap.h (GetMapNumberAt slot 16, GetRegionNumberMapIsIn, Start/EndMovePlayerPos), CGameEvent.h (_INLINE, the 0x005FB4B0
form), CScriptThing.h / CGameScriptInterface.h (FABLE_RETAIL_NSCRIPT: IsAlive 75, GetPThing 11, GetPos 6; IsCameraInScriptedMode 418, EntitySetFacingAngle 474),
CTCPhysicsBase.h, CTCCreatureNavigation.h, CTCPerceiveThing.h, CTCCreatureGenerator.h, CGameCameraManager.h. Model corrections the headers carry:
- The physics call at +0x7C is CTCPhysicsBase slot 31 ResetPosition (header slot order from the PDB; slot 30 is SetPosition; the first compile with
  SetPosition read `[edx+78h]` x3, the only diff).
- CTCCreatureGenerator +0xA1 is Ego_r's DoNavCheckOnGeneration (HEAD: Teleported); CWorld +0x12F DisplayMiniMapOnRegionLoad (HEAD: AllowRegionLoad);
  CWorldMap slot 16 GetMapNumberAt (HEAD: GetRegionAt); slot 77 IsPlayerCharacter (HEAD: IsCreature); slot 474 EntitySetFacingAngle (HEAD: SetThingHeading).
The object now emits only shared-header pick-any COMDATs (GetTC<T> x4, CGameEvent inlines, CThing accessors, bitset/vector helpers): pk EQ=5 NEQ=0
NOADDR=20; none of nf437's ?FindTC@@ / ?FindTCPick@@ / ?GetComponents@CThing@@ helpers remain (llvm-nm).

Headers (add-only, declarations only):
- engine/CThingCreatureBase.h `FABLE_RETAIL_CTHINGCREATUREBASE_SETUPDATEMOVEMENTVECTORTHISFRAME` (in my set).
- engine/CTCCarrying.h `FABLE_RETAIL_CTCCARRYING_UPDATECARRIEDOBJECTS` (Ego_r 0x006C68C0 / FableWin 0x02217820 ?UpdateCarriedObjects@CTCCarrying@@QAEXXZ,
  retail 0x006A1D60 landed). Not in BEH30/BEH31's named set; not in BRIEF_DEF25's set (the *Def / NUISystem / COccupiableDef / COpinionReactionManager /
  CReactionMatch* headers).
hdrcheck2: default and all 119 pre-existing macro checks `=same` (the new macro itself DIFF, as expected); every assert in both headers was already pinned
(FABLE_STATIC_ASSERT_AT). Includer proof: 1,773 includers, 1,773 SAME / 0 DIFF / 0 ERR (logs/ppid_pp.txt). Diffs: logs/*.h.diff.

Checks: pk 0 NEQ x2; GATE2 OK 2/2; relocation symbols (logs/relocs.txt): ___security_cookie / @__security_check_cookie@4 / the CVectorMap LowerBound
0x0040F020 as HEAD, plus ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z = this run's 0x00661EA0 self (Ego_r + FableWin);
land_check pre (no-claim copy, T3PORT=0089b780:nf437): PASS.
Tables: TABLE_CHANGES deletes `?SetAsGameStatePersisted@CTeleportThing@@QAEX_N@Z 00661ea0 0089b780` (only emitter; witness in this run).
DERIVED_TABLE_CHANGES (NF501, expected from post's witness stage): add `?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z 00661ea0 0089b780`.
EXPECTED_MOVES (trksim2: rows + SELF_SYMBOLS + relabel + TABLE_CHANGES + DERIVED): 0x00661EA0 split_unknown -> agree_pdb (0x0089B780 stays agree_pdb).
T3: nf437 (`T3_PORTED.tsv`): its unit is only 0x0089B780 now; close the family line when uTP lands.
Hand step: the row / test files of 0x00661EA0 keep the basename `CThing_SetAsGameStatePersisted_00661ea0*` (rename to
`CThingCreatureBase_SetUpdateMovementVectorThisFrame_00661ea0*` if the landing renames files).
RELOC_NAME: the strict grade of 0x0089B780 warns `?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z -> 00661ea0 labelled 'CThing::SetAsGameStatePersisted'`
(the stale catalog label this run's relabel.tsv fixes). Only LANDVERIFY_STRICT_RELOCS=1 makes it fatal and no landing tool sets it; if the land grade uses it,
apply relabel.tsv after pre and before land. Base check: orig/, HEAD tests, both header bases, the nf437 line and the CTeleportThing delete line all match main.
