# P5C_RD_1: three shared .rdata floats are compiler literals (agent C, PLAN5 round 1, ruling 2)

The kit respells the binders of three shared .rdata floats to the compiler's literal spellings. Each binder writes the literal in place
of a named constant.

| address | retail bytes | value | spelling |
|---|---|---|---|
| 0x0122DEDC | 00000000 | 0.0f | `__real@00000000` |
| 0x01238E00 | 610b363b | 1/360 | `__real@3b360b61` |
| 0x0128F608 | db0fc940 | 2*pi | `__real@40c90fdb` |

**Evidence (DECISIONS.tsv, basis `compiler`).**
- No PDB data or public record names any of the three addresses. The landed rows spelt them 8 ways.
- Each address is read by unrelated TUs. 0x0128F608 is read by game code (0x00B4AC10) and by libpk (0x00C0B4C0, 0x00C2D520). Only the linker's COMDAT literal pool gives one address to all of them. A `static const float` in a TU emits its own `_X` data object, which is what the old spellings showed.
- A probe with the lane VC7.1 (/O2 /Oy) compiles `return 0.0f;` to `fld dword ptr [__real@00000000]`, which is retail 0x004DF485's shape.

**Built with:** `respell_batch.py prep` / `build --headers` at 2b2a1419a4. The source edits came from one script (lane scratch `edit_rd.py`).
- **16 owner rows:** 14 respelt rows and 2 rows that only include the changed header (0x00C3A7D0, 0x00C45940). Each is proven by objeq_rename / leafeq (16 RENAME + 16 LEAFEQ lines).
- **Header:** `libpk/CFader.h` loses `static const float kTwoPi`, and its inline WrapAngle writes `6.28318531f`. It has 202 includers, and 2 preprocess differently (both kit rows).
- **TABLE_CHANGES:** 5 deletes, 3 adds and 1 rewitness.
  - Deleted: `?g_CombatMinDistance@@3MA`, `?g_zero_0122dedc@@3MB`, `?kTwoPi@CRampedParam@@2MB`, `_ONE_OVER_360`, `_s_oneOver360`.
  - Added: the three `__real@` lines.
  - `_kTwoPi` stays with a new witness: 0x00C25E20, 0x00C25E50 and 0x00C25F40 still define an unused `static const float kTwoPi` (DEFINER_KEPT.tsv).
- **Tracker moves: 1.** 0x0122DEDC goes split_unknown -> agree_std through the tracker's `__real@` rule.
  - respell_batch predicted 0; its tracker check found the move (FINDINGS.tsv), and EXPECTED_MOVES carries it.
  - 0x01238E00 and 0x0128F608 stay split because of the LEFT row below and the three `_kTwoPi` definers.

## Gate

Gated at ef80fc44ec (third gate): **KIT_P5C_RD_1_GATES_PASS**. The log is `logs/land_check.log`.

| Step | Result |
|---|---|
| 1 | include_gate: 14 changed paths, 1 includer line (0x00B4B720, the scalar deleting destructor that includes 0x00B4AC10, carried) |
| 3 | 9 table lines; 0 respelt selves; 0 descriptive lines left on an old spelling |
| 3b | residual binders 0 |
| 4 | regrade **17 / 17** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 4b | header equivalence: 155 includers, 2 differ (kit rows only) |
| 5 | pk_all EQ 6, NOADDR 81, NEQ 0 gained (2 NEQ copies the HEAD objects also have, unchanged) |
| 6 / 6b | vtgate2: 1 object with a vftable, OK; strong-definition 0 clashes (2 HEAD debt) |
| 7b | owner link: LNK2005 / LNK1169 lines 3 on both sides, 0 gained |
| 7d | LEAFEQ PASS on all 16 |
| 8 | moves **1**, expected 1; 0 addresses gain a spelling outside EXPECTED_MOVES |

**Row fix found by the gate.** At HEAD, 0x0089D340 emitted `?EntityGetHearingRadius@CGameScriptInterface@@QBEM...`: its local class model declared the member non-virtual, and the census reads it LEAF_NOT_GRADED. Under the strict leaf rule the first gate stopped at regrade 16/17. The member is now `virtual`, as engine/CGameScriptInterface.h has it (slot 643). The object emits the Leaf spelling `UBEM`, and OWNERS / LEAFEQ carry it. vtgate2 passes (1 object with a vftable, OK).

## LEFT / T3

- **0x00B314E0 CEngineCamera::Process (LEFT.tsv, T3_ADD.tsv).** Written with literals, VC7.1 folds 2*pi * 1/360 into one constant. Retail multiplies by 0x01238E00 and 0x0128F608 separately. The row keeps `?g_TurnsPerDegree@@3MB` / `?g_TwoPi@@3MB`.
- **Follow-on RD_2 (coordinator, 2026-12-17):**
  - the 0x00B314E0 probe (two inline helpers is the likelier reading);
  - the three unused `_kTwoPi` definers, dropped so 0x0128F608 closes;
  - kPi 0x0128F604, kMinusPi 0x012B1EB8 and g_DegreesPerTurn 0x01238020.

## Known

- decisions_check: all checks pass except `FAIL COVERAGE 0128f608: 1 binding rows not in the kit: 00b314e0`. That is the LEFT row above, and it is in T3_ADD.tsv; the coordinator accepts it.
- None of the rows are in RESERVED.tsv or SHARED_ROWS.tsv.
- The header change needs a census delta after landing; the coordinator runs it before RD_2.
- Correction to P5C_TOOLS_FS's README (also in P5C_TOOLS_FS2): it says all three `mult_to_stay_off_table` records are function-local, but that holds for Ego_r only. FableWin has two at module scope and one in an S_BLOCK32 of `CTCTavernGameCardBlackjack::DealCard`.

## Landing block

- Queue subject: `land: P5C_RD_1, three shared .rdata floats respelt as compiler literals (__real@), 16 rows, 1 tracker move`
- Body: `PLAN5 ruling 2. 0x0122DEDC / 0x01238E00 / 0x0128F608 are the COMDAT literals __real@00000000 / __real@3b360b61 / __real@40c90fdb: 14 binder rows and libpk/CFader.h write the literal in place of a named constant (respell_batch --headers, objeq_rename / leafeq). 0x00B314E0 is left (its literals constant-fold). Gated: 1 move = expected.`
