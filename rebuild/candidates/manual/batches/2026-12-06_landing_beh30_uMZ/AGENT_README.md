# runs/uMZ (agent BEH30, 2026-12-06): T3 nf437, the three Maze rows onto the shared headers -- READY (stands on HEAD alone)

Worktree HEAD 19be25b621. Three of nf437's six open rows (the line, keyed `family`, names 0x008385B0 landed under BEH24 plus six more): each
row-local Methods / MazeThing / MazeTable / MazePointer model is replaced by the shared headers, in the form of the landed same-class rows
0x00954900 Cleanup (macro set, GetCreature().GetTC, CIntelligentPointer<CThingCreatureBase>) and 0x00956060 Update (CMazeBattleDef sub-def).

| address | self (old -> new; new = Ego_r + FableWin) | grade (overlay = HEADERS/) |
|---|---|---|
| 0x009547D0 | `?OnActivate@ShieldMethods@@QAEXXZ` -> `?OnActivate@CAIStateGroup_MazeShieldedChase@@UAEXXZ` | RELOCATION_MATCH PASS, strict headers + strict leaf (first compile EQ) |
| 0x00954E30 | `?IsRunnable@LightningMethods@@QAE_NXZ` -> `?IsRunnable@CAIStateGroup_MazeTutorialBattleRespondToLightning@@UAE_NXZ` | RELOCATION_MATCH PASS, strict (2nd compile: FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR) |
| 0x00954B50 | `?IsRunnable@TeleportMethods@@QAE_NXZ` -> `?IsRunnable@CAIStateGroup_MazeTutorialBattleTeleport@@UAE_NXZ` | RELOCATION_MATCH PASS, strict (3rd compile: the elapsed frames in a named float local) |

Bindings (each row's header comment has the detail): TCI_BOSS / TCI_TARGETING through CThing::GetTC / PeekTC (GETTC_EXPANDED); the interface-8
temporary of 0x009547D0 = ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z (expanded, as 0x00974564); slot 29 of the
targeting component = ?GetPBestEnemyCreatureForAttack@CTCTargetingBase@@UBEPAVCThingCreatureBase@@XZ (CTCTargetingAI vtable 0x012411FC slot 29 =
0x004DDAE5); 0x00954C60 = ?FindHitEvent@CAIStateGroup_MazeTutorialBattleRespondToLightning@@IAE_NXZ; 0x008C3510 =
??$GetSubDef@VCMazeBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCMazeBattleDef@@@@@Z (HEAD's row-written body under the made-up spelling is gone; the shared CDefClassBase_GetSubDef.h template supplies the pick-any COMDAT body under the PDB spelling, as in 0x00956060);
0x006EDC50 = ?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z. Tests: HEAD's (standalone; registered PassPatterns `<addr>_TEST PASS`).

Headers (in my set: engine/CAIStateGroup*.h; neither in BRIEF_DEF24's): add-only
`FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_FINDHITEVENT` (protected FindHitEvent declaration; its two unpinned
FABLE_STATIC_ASSERTs pinned AT(40) / AT(41), their old lines) and `FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT_ISRUNNABLE` (the slot-11
override declaration, no new slot; every assert already pinned). hdrcheck2 (`logs/hdrcheck2.txt`): both CHANGED, default and every existing macro
`=same`. Includer proof (`logs/ppid_pp.txt`): 10 includers, 10 SAME / 0 DIFF / 0 ERR. Diffs: `logs/*.h.diff`.

Checks: pk_all (`PK_post.tsv`) 0 NEQ x3; vtgate2 GATE2 OK 3/3; relocation symbols (`logs/relocs.txt`): only established bindings plus
FindHitEvent (NOBIND -> DERIVED_TABLE_CHANGES add); land_check pre (no-claim copy, T3PORT the three nf437 lines): PASS.

Tables: TABLE_CHANGES deletes 8 made-up lines, every one witnessed by a row of this run and emitted by no other landed source (source grep):
MazeCreaturePointer(Base) x3 (0x009547D0), MazePointer(Base) x3 + MazeDefinitionNative::GetSubDef (witness 0x00954B50; 0x00954E30 also emits the
MazePointer pair, ported here), LightningMethods::HasBeenHitByLightning (0x00954E30). DERIVED_TABLE_CHANGES: add FindHitEvent -> 0x00954C60
(witness 0x00954E30). EXPECTED_MOVES (trksim2 with both files): 0x009547D0 / 0x00954B50 / 0x00954E30 rtti_identified -> agree_pdb, 0x00954C60
split_fixable -> agree_pdb.

T3: nf437 (`T3_PORTED.tsv`): the real land_check holds on the three addresses (named in the line's unit column); the line stays open on
0x0089B780 / 0x0089BB30 / 0x0093B8B0 (see NOTES / HELD), so drop these three from it or skip them at landing.
