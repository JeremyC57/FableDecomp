# C32X run tp6: five Codex pass 32 rows with ported tests (new rows), base HEAD 940d541ab1

| Row | Leaf | Test |
|---|---|---|
| 0x008E28F0 | `?FrameUpdate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ` | C32X port, links the row |
| 0x00957C30 | `?IsRunnable@CAIStateGroup_MinionBehaviourCrowdBase@@UAE_NXZ` | C32X port, links the row |
| 0x00961CA0 | `?IsRunnable@CAIStateGroup_IceTrollIcicleAttack@@MAE_NXZ` | C32X port, links the row |
| 0x0096AC20 | `?JumpToSafety@CAIStateGroup_WhisperRetreat@@IAEXXZ` | C32X port, links the row |
| 0x009216E0 | `?IsRunnable@CAIStateGroup_MinionFollowThing@@MAE_NXZ` | C32X port, links the row |

All five names are in Ego_r and FableWin (pdb egor,fablewin). Codex's row sources are used unchanged. The sixth row of the earlier plan,
0x00701010, has no Codex test; it follows as its own run.

## Landing order
Any order on HEAD 940d541ab1. The LowerBound family (lb1, lb2a/b/c) is in HEAD, which cleared these rows' LNK2005 hold.

## Test ports (runs/tp6/tests/, the same text as ovr/)
Each test's header comment lists its changes. In short:
- `FABLE_TEST_LINK_SUBJECT` replaces Codex's include of the row file. No linker pragma.
- Where Codex aliased the subject into a vtable slot, the port calls it non-virtually (qualified call).
- 0x008E28F0 defines the protected static `CMainGameComponent::ConstantFPS` and reaches it through an explicit instantiation, as the landed
  0x007AA880 test does.
- 0x0096AC20 does not include the action headers. It declares test-only classes with the same names and signatures as the observers.
- Landed callees that Codex linked from definer objects get test models over the fixture layout. This is R-HOSTMODEL debt, one DEBT.tsv
  line per row.
Results (evidence/TEST_RUNS.txt, the verifier-built executables). Every count equals Codex's linked run:
- 008E28F0: 8064 cases PASS.
- 00957C30: 2048 cases PASS.
- 00961CA0: 768 cases PASS.
- 0096AC20: 252 cases PASS.
- 009216E0: 2560 cases PASS.

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS, strict and plain, all five. Warnings: none. Purity genuine (source and test). Banned text: none.
- pk_all: no NEQ (EQ 4 / 6 / 8 / 3 / 5).
- Gained-copy check (evidence/GAINED.txt): 0 holds.
- objcheck9: 0 bad. vtgate2 (0x00961CA0): GATE2 OK.
- Link against HEAD 940d541ab1 definers (evidence/LINK_HEAD_940d541ab1.txt):
  - Objects: the five row objects, plus each row's definers and the 33 LowerBound TUs (including owners 0x0040F020 / 0x004365B0), all
    compiled from HEAD. 0 duplicates.
  - Every LowerBound copy is COMDAT selection 2, 60 bytes, sha1 7fc0626bb2fd.
  - GATES.txt's `link: FAIL 00957c30` is mkrun's no-object count. Its definer 0x00643B3B grades NO_SWEEP and leaves no object. Compiled by
    hand from HEAD, it defines only the stand-in `?IsAwareOfThing@CTCPerceiveThing_Methods@@QAEJXZ`, so the row's pick-any
    `?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ` has no partner. 0 duplicates with it added.
- Strong-copy indexes at HEAD (evidence/STRONGIDX.txt): one candidate, `CThing::GetPBaseDef` in 0x0083AF60. Compiled from HEAD it defines
  another spelling (`CDefPointer<CDefPointee>`), so there is no copy of the row's symbol: 0 duplicates.

## Tracker (evidence/TRACKER_SIM.tsv; baseline trk/rec.json rebuilt at 940d541ab1, own increment)
3 moves, 0 new splits: 0x008E28F0, 0x00961CA0 and 0x009216E0 go `-` -> agree_pdb. 0x00957C30 and 0x0096AC20 are agree_pdb at HEAD already
(their callers bind the same spellings) and stay so. EXPECTED_MOVES.tsv lists the three.

## Landing files
- TABLE_CHANGES.tsv: 9 `add` lines, from the rows' relocation identity pairs.
- MANIFEST_RELABEL.tsv: 4 rows.
- SELF_SYMBOLS.tsv: 5 rows.
- NAME_FIXES / DESCRIPTIVE_NAMES / BOUNDS / T3_PULL / CATALOG / HAND_TABLE: header only.

## T3_PORT_QUEUE lines settled
None. A case-insensitive grep of rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv finds no line for the five addresses.
