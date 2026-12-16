# N1_TOOLS5: step 3d's orphan census reads operator and special-member symbols

Two patches against the origin tip (they pass `git apply --check` at `b371eb5786`):
- `patches/01_orphan_check_operator_tokens.patch` (`coordinator/kit/orphan_check.py`): operator tokens, plus the preprocessed-text narrowing;
- `patches/02_respell_batch_two_callee_pairs.patch` (`naming_batch/respell_batch.py`): leafeq with up to two callee pairs, one LEAFEQ line each. This is the N1_K6P lane change; gate step 7d already reads every line.
 Nothing
changes until the coordinator applies them. The test is `test_n1_tools5.sh WT [OUT]`
(`logs/test_n1_tools5.log`).

**Tracker moves: 0** (tools only).

## Why (N1_K6O, coordinator ruling 2026-12-16)
- **The miss.** Step 3d read 0 candidate objects for `??MCCharString@@QBE_NABV0@@Z`, a symbol N1_K6O removes. `tokens()` knew only the codes
  `??0`, `??1`, `??4`, `??_G`, `??_E` and `??_7`. It gave an operator symbol no identifier, so no row was compiled, and 3d "passed on
  nothing".
- **What a hand census found.** 125 landed objects define that symbol (N1_K6O `logs/MCCHARSTRING_EMITTERS.tsv`).

## The change
`tokens()` reads every MSVC operator and special-member code:
- `??<x>`, with x = 0-9 or A-Z: ctor, dtor, new, delete, `=`, `>>`, `<<`, `!`, `==`, `!=`, `[]`, conversion, `->`, `*`, `++`, `--`, `-`,
  `+`, `&`, `->*`, `/`, `%`, `<`, `<=`, `>`, `>=`, `,`, `()`, `~`, `^`, `|`, `&&`, `||`, `*=`, `+=`, `-=`;
- `??_<x>`, with x = 0-9 or A-Z: the compound assignments, vftable, vbtable, vcall, guard, vbase dtor, deleting dtors, closures,
  iterators, `new[]`, `delete[]`;
- `??__<x>`: the dynamic initialiser and atexit destructor of a static.

Each code gives the same tokens a ctor or dtor does: the class and every enclosing scope (N1_TOOLS3), or the template's name for a
template class. The RTTI records are read apart:
- `??_R0?AV<class>@@@8` gives the class;
- `??_R1...<class>@@8` gives the class, the last scope before `@@8`;
- `??_R2`, `??_R3` and `??_R4<class>@@` give the class.

Two kinds still give no token, as before: string literals (`??_C@`), and the global operators (`??2@YAPAXI@Z`), which have no class.
Ctor, dtor, `??_G`, `??_7` and plain members keep exactly their old tokens.

## Narrowing (advisor ruling on N1_K6O)
- **Which symbols.** The narrowing covers an operator symbol: `??<x>` for x in 2, 3, 5-9 and A-Z, the compound assignments `??_0`..`??_6`,
  and `??_U` / `??_V`. Such a symbol is first censused by its class tokens. Then it keeps only rows whose own source spells the operator,
  or whose gcc-preprocessed text defines it (the spelling, a parameter list, an optional const or throw, then a body).
- **What it misses.** A row that only calls a header-declared operator references an external symbol, and the census pairs bind that.
  Rows that also define the operator are caught.
- **What keeps the class-token route.** `??4` (it can be compiler-generated, with no text), `??0` / `??1`, and the other `??_x` specials.
- **The preprocessing is shared.** It is the same gcc `cpp` text the symbol cache already keys on (`pptext`, memoised), so the cache key
  is unchanged.

## Test (`logs/`)
- **A (unit, `test_n1_tools5_A.log`): TEST_N1_TOOLS5_OK.**
  - Operator codes give their class.
  - `??0`, `??1`, `??_G`, `??_7`, members, literals and global new are unchanged.
  - Unpatched, `??M` gives no token.
- **B (the shared gate on kit N1_K6O). These are the runs this kit is built on, not re-run by the script.**
  - Unpatched: `orphan check: 0 landed candidate objects` (`K6O_unpatched_3d.txt`, from N1_K6O's own gate log).
  - Patched: `operator ??MCCharString@@QBE_NABV0@@Z: 32706 class-token rows, 486 define or spell it`. That leaves 483 candidates;
    395 hit the cache and 88 were compiled (`K6O_patched_land_check.log`). Step 3d stops: 226 landed objects define the symbol
    (`K6O_patched_ORPHANS.tsv`).
  - Coverage (`coverage.txt`): all 125 definers of the N1_K6O opt-in probe and all 16 graded leaf rows that call the copy are in the set.
    101 more definers sit outside the opt-in probe.
  - `??MSymbolString`: 1 class-token row (the kit row 0x009E6FA0), 0 after narrowing.
  - Time: about 5 minutes for 3d in a warm lane. The cold unnarrowed run was stopped on the coordinator's instruction.
- **Not in this kit (pending the shape ruling):** the step 3n change for one `emitter:` line per byte shape.
