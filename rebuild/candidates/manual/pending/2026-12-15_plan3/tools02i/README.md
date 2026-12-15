# tools02i: land_check step 3c checks one name, one address on self_symbols, and that descriptive_names follows a respell

One patch against origin d7a0bc1bca (tools02h applied). `git apply --check` is clean. Nothing changes until the coordinator applies it.

| file | what |
|---|---|
| `patches/01_self_multi_check.patch` | new `coordinator/kit/self_multi_check.py`; `coordinator/kit/land_check.sh` calls it as step 3c |
| `test_tools02i.sh WT [OUT]` | synthetic cases, a replay of real landings, and the land_check wiring; prints `TEST_TOOLS02I_OK` (`logs/test_tools02i.log`) |
| `logs/history_25_landings.txt` | the check run over the last 25 commits that changed self_symbols.tsv, each against its parent |

## The gaps (CENSUS_LINK follow-on 2; V01)
1. **One name, one address is not checked on self leaves.** `bindings_multi_check.py` covers reloc_bindings, with 45 allowed
   multi-target symbols. But self_symbols.tsv holds **1,032 symbols at 2 or more addresses** (4,093 addresses), and only 2 of the
   census's 382 strong two-home symbols are among the 45.
2. **A respell can leave descriptive_names on the old spelling.** V01 (landed f63f684ce8) gave 0x004C6FB0 `??0CMessageBase@NTCMessages@@QAE@XZ`,
   but descriptive_names.tsv line 204 still spells `??0CMessageBase@@QAE@XZ`. The address's self line was an *add*, so the tracker read
   agree_pdb and no gate looked at the descriptive line.

## The patch
`self_multi_check.py HEAD_SELF NEW_SELF NEW_DESCRIPTIVE [SELF_MULTI_OK.tsv]` runs in land_check step 3c. That is after the kit's tables,
self lines, drops and descriptive lines are applied, and before 3b. HEAD's self_symbols comes from `git show HEAD:`.
- **A. Baseline check.** The HEAD conflicts are accepted as they are (1,032 today). The run stops when a symbol gains an address it did
  not have at HEAD, whether a new conflict or an old one widened. The kit's optional `SELF_MULTI_OK.tsv` (`symbol address reason`)
  excuses one pair with a stated reason.
- **B. Descriptive check.** For every address whose self lines the kit added or changed, a descriptive_names line that spells anything
  other than the new self stops the run. The kit must delete or replace it in DESCRIPTIVE.tsv.
- The script prints the HEAD / now counts and each stop (`SELF_MULTI.txt` in the gate's work dir).

## Test (`logs/test_tools02i.log`)
| case | result |
|---|---|
| A1 no change (a HEAD conflict present) | passes, `HEAD 1, now 1` |
| A2 a self respelt onto a name another address has | stops (A) |
| A3 a HEAD conflict gains a third address | stops (A) |
| A4 the same pair listed in SELF_MULTI_OK.tsv | passes |
| A5 a respell that leaves the descriptive line on the old spelling | stops (B) |
| A6 the same respell with the descriptive line deleted | passes |
| B1 the V01 landing f63f684ce8 against its parent | stops on 0x004C6FB0's descriptive line, and on nothing else |
| B2 the tip against itself | passes: `HEAD 1032, now 1032` |
| C the patched land_check.sh | step 3c sits after the descriptive step and before 3b, and stops the chain |

**History** (`logs/history_25_landings.txt`): over the last 25 landings that changed self_symbols, only V01 stops. None of the others
widens a conflict; three of them shrank the count (1,035 -> 1,033 -> 1,032). There are no false positives.

The 0x004C6FB0 line itself is the coordinator's: its K kit deletes it with the descriptive_names sweep.
