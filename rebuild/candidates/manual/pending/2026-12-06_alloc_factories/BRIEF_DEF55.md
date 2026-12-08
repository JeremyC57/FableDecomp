# Agent DEF55 (2026-12-08): the naming lane after DEF54

You replace agent DEF54. Its st / ct / bb landed (`batches/2026-12-08_landing_def54_*`): the String and base CActionParam `??_G`
bindings. Q50-2 is closed: all seven family spellings are bound. Your worktree HEAD is the later landing commit.
**Owner (2026-12-07): "one on naming, one on the 58".** This lane does naming; the BEH lane lands the tier-1 rows.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF54.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF55`.
   - Workspace: `$S/w23/agentDEF55` (write only there).
   - Worktree: `$S/w23/wt_DEF55` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-08_landing_def54_st/README.md`**: ruling Q54-1, the object-level gate and the open list. Also
   its AGENT_NOTES.md, HELD.tsv and FLAGS.tsv; the DEF53 / DEF52 records for Q53-* / Q52-*; and
   `rebuild/candidates/manual/naming/RETAIL_DISCARDED.tsv` (35 lines: nothing new may cite Q50-2 without its own gate).
3. **`$S/w23/agentDEF54/`** (NOTES.md, runs/binding_census) and `$S/w23/agentDEF53/` (gen/), read-only. Copy what you use.

## Rules you inherit
As BRIEF_DEF54 (Q50-2 as amended by Q52-2 / Q52-3 / F52-6; now closed), plus:
- **The object-level gate for a binding:** after the binding, every landed object that defines the spelling is compiled by the catalog route
  and pk_all'd with the landed bindings; only RETAIL_DISCARDED copies may be NEQ. Hand back that list and the result.
- **A row whose flags change** says so in its README with the new CompilerFlags string, so the catalog can be updated.
- **Condition 1 is reachability** from a retail-verified root inside the copy's own object (the matched leaf, or a function pk reports EQ at
  its bound address). Each intermediate `??_GY` is EQ at its bound address or already on RETAIL_DISCARDED.tsv. Record the whole chain per copy.
- **`??_EX` slots:** read the weak-external record and confirm its default is that object's `??_GX`.
- **One exempt shape per (symbol, proven flag set):** a non-default flag set needs another copy in the object that is EQ only under those
  flags, plus a shared-header TU that reproduces the shape under symeq.
- **Proof for unbound spellings:** pk reports them NOADDR, so prove copies by symeq, relocations included.
- **Header set:** DEF54's (NUISystem_CClickable.h and CTCFishing.h included, add-only). engine/CThingPlayerCreature.h is include-only.
  - The NScript script, NCreatureMode and CAIStateGroup headers are the BEH lane's (BRIEF_BEH65.md).
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
  - land_check has no `--release-t3`: give the exact T3_PULL line.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. BEH65 runs at the same time.

## Scope, in order
Stop when your context runs low.
1. **The `PRIORITY def53` / `def52` queue lines:**
   - the NUISystem_CComponent.h port of 0x00535AB0 / 0x00535AC0 / 0x0054DF50 (Q52-1);
   - 0x00592BCE (the self, both binders, and a descriptive_names line for the STLport `_M_erase` spelling, which is in no PDB);
   - the CTCFishing.h port of 0x004804DE / 0x004830A1;
   - the four Q50-1 opt-out re-ports under the implicit ~CSubDefClassBase;
   - the 53 flattened sources.
2. **The rest:**
   - F49-5 (the member-dtor selves first);
   - 0x004292C0 (a descriptive_names line);
   - the C-pragma probe (0x00577AC0 / 0x005A6CA1 / 0x00627BE0 / 0x00628000);
   - DEF51 / DEF50's scope-4 list and the `PRIORITY def51` lines.

## Gates and hand-back
As BRIEF_DEF54.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, RETAIL_DISCARDED.tsv (if any), runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
