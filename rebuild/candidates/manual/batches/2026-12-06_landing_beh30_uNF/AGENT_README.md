# runs/uNF (agent BEH30, 2026-12-06): T3 nf437, 0x0089BB30 and 0x0093B8B0 onto the shared headers -- READY (stands on HEAD alone)

Worktree HEAD 19be25b621. Two more of nf437's rows (with uMZ, five of six; 0x0089B780 stays open, HELD.tsv).

| address | self (old -> new) | grade (overlay = HEADERS/) |
|---|---|---|
| 0x0089BB30 | `?EntitySetThingAsWantingMoney@CGameScriptInterface@@UBEXABVCScriptThing@@J@Z` (unchanged) | RELOCATION_MATCH PASS, strict headers + strict leaf (2nd compile: the CCharString temporary a named local, built before the argument pushes) |
| 0x0093B8B0 | `?IsStillRunnable@CAIStateGroup_SeekEnemyAccess@@QAE_NXZ` -> `?IsStillRunnable@CAIStateGroup_SeekEnemy@@ABE_NXZ` (Ego_r + FableWin, private const) | RELOCATION_MATCH PASS, strict (first compile EQ) |

0x0089BB30: the CThing_Retail / CTCBase_Retail / CTCMoneyReceiver_Retail / local CCharString models and their FABLE_FORCEINLINE lookup helpers (the nf437
COMDATs) -> CThing.h GetTC (FableWin ??$GetTC@VCTCMoneyReceiver@@@CThing@@, expanded), CScriptThing.h, fable_string.h, CThing::AddTC 0x004C9D60, the
landed 0x0089D3A0 form. CTCMoneyReceiver has no engine header: declared in the row over the shared CTCBase (Ego_r: 0x10 bytes, AmountOfMoneyWanted
+0x0C) with FableWin's inline StatGetInterfaceType / SetAmountOfMoneyWanted, as the landed ctor row 0x004D49DD declares it.
0x0093B8B0: CAIStateGroup_SeekEnemy.h (FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29, as the landed Update 0x0093B9F0), CThing::PeekTC x2, CTCTargetingBase slot 29,
NCreatureAI.h (IsWillingToAttackTarget / IsAwareOfThing), CTCPerceiveThing.h; the made-up global `?g_TargetPerceptionFrameScale@@3MA` 0x012925B8 is the
.rdata float literal 15.0f (bytes 0x41700000): the row writes `15.0f` (__real@41700000). Tests: HEAD's (registered PassPatterns).

Header: engine/CTCPerceiveThing.h (not in BEH29/BEH30's named set; not in BRIEF_DEF24's set either -- DEF's are the *Def / NUISystem / COccupiableDef
headers): add-only `FABLE_RETAIL_CTCPERCEIVETHING_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE` -- FableWin.pdb 0x02B80040
?GetFramesSinceDirectlyPerceivedThing@CTCPerceiveThing@@QBEJXZ (one PDB; Ego_r has no copy, retail expands it: `mov eax,[ebx+1Ch]`) with its body; the
existing declaration kept under #else. Every assert already pinned. hdrcheck2: default and all 35 macro checks `=same`. Includer proof: 95 includers,
95 SAME / 0 DIFF / 0 ERR. Diff: logs/CTCPerceiveThing.h.diff.

Checks: pk 0 NEQ x2; GATE2 OK 2/2; relocation symbols: established bindings only; land_check pre (no-claim, T3PORT nf437 x2): PASS.
Tables: TABLE_CHANGES deletes `?g_TargetPerceptionFrameScale@@3MA 012925b8 0093b8b0` (only emitter). HAND_TABLE_CHANGES: its descriptive_names.tsv line
(012925b8) goes too (data_vas.tsv follows). EXPECTED_MOVES: 0x0093B8B0 split_fixable -> agree_pdb; 0x012925B8 agree_descriptive -> (no record: a literal).
T3: nf437 (`T3_PORTED.tsv`): drop 0x0089BB30 / 0x0093B8B0 from the line's unit (or skip them); 0x0089B780 keeps it open.
