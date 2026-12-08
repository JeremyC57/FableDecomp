# Agent DEF54 (2026-12-08): the naming lane after DEF53

You replace agent DEF53. Its oe / rb / sg / ra and the State / ULONG / SLONG bindings bs / bu / bl landed
(`batches/2026-12-08_landing_def53_*`). Your worktree HEAD is the later landing commit.
**Owner (2026-12-07): "one on naming, one on the 58".** This lane does naming; the BEH lane lands the tier-1 rows.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF53.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF54`.
   - Workspace: `$S/w23/agentDEF54` (write only there).
   - Worktree: `$S/w23/wt_DEF54` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-08_landing_def53_oe/README.md`**: rulings Q53-1 to Q53-3, the object-level gate
   (`coordinator/OBJECT_GATE.txt`) and the open list. Also its AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv, FLAGS.tsv and `binding_census/`;
   the DEF52 record (`2026-12-07_landing_def52_eb`) for Q52-1 to Q52-4; and `rebuild/candidates/manual/naming/RETAIL_DISCARDED.tsv`.
3. **`$S/w23/agentDEF53/`** (NOTES.md, gen/ with q3chain.py, runs/binding_census, held/str), read-only. Copy what you use.

## Rules you inherit
As BRIEF_DEF53 (Q50-2 as amended by Q52-2 / Q52-3 / F52-6), plus:
- **The object-level gate for a binding:** after the binding, every landed object that defines the spelling is compiled by the catalog route
  and pk_all'd with the landed bindings; only RETAIL_DISCARDED copies may be NEQ. Hand back that list and the result.
- **A row whose flags change** says so in its README with the new CompilerFlags string, so the catalog can be updated.
- **Condition 1 is reachability** from a retail-verified root inside the copy's own object (the matched leaf, or a function pk reports EQ at
  its bound address). Each intermediate `??_GY` is EQ at its bound address or already on RETAIL_DISCARDED.tsv. Record the whole chain per copy.
- **`??_EX` slots:** read the weak-external record and confirm its default is that object's `??_GX`.
- **One exempt shape per (symbol, proven flag set):** a non-default flag set needs another copy in the object that is EQ only under those
  flags, plus a shared-header TU that reproduces the shape under symeq.
- **Proof for unbound spellings:** pk reports them NOADDR, so prove copies by symeq, relocations included.
- **Header set:** DEF53's, plus engine/NUISystem_CClickable.h (add-only, Q53-3). engine/CThingPlayerCreature.h is include-only.
  - The NScript script, NCreatureMode and CAIStateGroup headers are the BEH lane's (BRIEF_BEH64.md).
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
  - land_check has no `--release-t3`: give the exact T3_PULL line.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. BEH64 runs at the same time.

## Scope, in order
Stop when your context runs low.
1. **The String binding (DEF53's held/str):** the NUISystem_CClickable.h opt-in, 0x0054DB10 / 0x0054DF50 / 0x0055FEC0 / 0x0055B040, and
   0x0054DAE0's ctor name.
2. **The base binding, last:** 0x0041C88F → `??_GCActionParam@NUISystem@@UAEPAXI@Z`, under the reachability rule, with the census over
   every tree and the RETAIL_DISCARDED lines.
3. **The `PRIORITY def54` / `def53` / `def52` queue lines:**
   - the NUISystem_CComponent.h port of 0x00535AB0 / 0x00535AC0 / 0x0054DF50;
   - 0x00592BCE;
   - the CTCFishing.h port;
   - the four Q50-1 opt-out re-ports;
   - the 53 flattened sources.
4. **The rest:** F49-5, 0x004292C0 (a descriptive_names line), the C-pragma probe, and DEF51 / DEF50's scope-4 list.

## Gates and hand-back
As BRIEF_DEF53.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, RETAIL_DISCARDED.tsv (if any), runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
