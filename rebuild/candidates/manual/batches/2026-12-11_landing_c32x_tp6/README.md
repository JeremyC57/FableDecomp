# Landing c32x_tp6 (2026-12-12): five Codex pass 32 rows freed by the LowerBound family (tests ported)

Agent C32X (test-port run tp6); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, on
top of `batches/2026-12-11_landing_c32x_lb2a/b/c` (940d541ab1), which together with lb1 cleared the LowerBound hold. Codex's sources are used
unchanged. Agent README: AGENT_README.md. The sixth freed row, 0x00701010, has no Codex test and follows as its own run.

| address | row (names in Ego_r + FableWin) | grade | test cases |
|---|---|---|---|
| 0x008E28F0 | NCreatureMode::CModeThunderLightningStorm::FrameUpdate | RELOCATION_MATCH | 8064 |
| 0x00957C30 | CAIStateGroup_MinionBehaviourCrowdBase::IsRunnable | RELOCATION_MATCH | 2048 |
| 0x00961CA0 | CAIStateGroup_IceTrollIcicleAttack::IsRunnable | RELOCATION_MATCH | 768 |
| 0x0096AC20 | CAIStateGroup_WhisperRetreat::JumpToSafety | RELOCATION_MATCH | 252 |
| 0x009216E0 | CAIStateGroup_MinionFollowThing::IsRunnable | RELOCATION_MATCH | 2560 |

## Test port
Linked mode, no linker pragma (banned-token scan 0 hits); every case count equals Codex's `linked-lld-run.log` (evidence/TEST_RUNS.txt).
008E28F0: the `ConstantFPS` alias becomes the explicit-instantiation access tag (the 0x007AA880 form). 0096AC20: the three aliased symbols
become small test-only classes of the same names and signatures. The rest call the row with a qualified call over modelled callees.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain RELOCATION_MATCH on each row's own `// Flags:`; tests PASS; purity genuine; pk_all 0 NEQ;
  objcheck9 0 bad; vtgate2 GATE2 OK (00961CA0); gained-copy check 0 holds. Link against HEAD 940d541ab1: 5 rows + 47 HEAD objects (each row's
  definers and the 33 LowerBound TUs), 0 duplicates. mkrun's `link: FAIL 00957c30` is a no-object count: definer 0x00643B3B grades NO_SWEEP; compiled
  by hand from HEAD it defines only a stand-in symbol, so nothing collides. Strong-copy index (rebuilt at 940d541ab1): one candidate, GetPBaseDef
  in 0x0083AF60, a different spelling, no duplicate (evidence/STRONGIDX.txt). T3_PORT_QUEUE: no line (case-insensitive).
- **Coordinator landing (logs/):** vland --land 5 wins of 5; objcheck 0 bad; manifest relabel 4 lines (module and name from the decorated symbol);
  multi-target 20 -> 20; one table `add` was already present (MISS dup add, 0x0096BF90 Sommersault Backward ctor).
- **Tracker:** exactly the 3 expected moves (008E28F0, 00961CA0, 009216E0 `-` -> agree_pdb), 0 new splits.

## Debt
- **R-HOSTMODEL, 5 lines (DEBT in AGENT_README / evidence):** each test links the row object but models its landed callees over the fixture
  layout (0096AC20: test-only classes stand in for CCombatActionBase and the two Sommersault action headers).

## Bookkeeping
The rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
