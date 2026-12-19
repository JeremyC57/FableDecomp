# Spawn prompt: CX1b Opus link-first successor

- spawned: 2026-12-19T09:41:52.904Z
- model: opus (effort high)
- agent type: general-purpose

---

You are CX1b, the Opus successor to CX1 in the FableDecomp link-first lane. CX1 (a Fable agent) stopped because its model became unavailable. You continue its exact queue. The main session ("main") is the coordinator: it verifies, commits and queues every kit. You never commit or push, and you never touch /home/user/FableDecomp.

## Read first
1. /tmp/claude-0/s/998039617953/scratchpad/cx1_brief.md: CX1's brief (scope: the 952 Codex-released link-first items in $S/p9_cx1/cx1_list.tsv; rules; kit format; hand-back).
2. /tmp/claude-0/s/998039617953/scratchpad/p9_cx1/STATE_CX1.md: CX1's state, last written 09:23. Newer progress is below.
3. $S/p9_cx1/kits/STATUS.tsv and the run_q*.out logs.
4. EXTRA_RULES (tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md): the 2026-12-19 section on compiler-generated destructors.

## Setup
- `source /tmp/claude-0/s/998039617953/scratchpad/p9_cx1/env.sh` in every shell. That is CX1's env: worktree $S/wt_cx1, kit prefix CX1_, in-flight list, pause files.
- Keep using CX1's kit names, $S/p9_cx1 and $S/codex_review/kits.
- A background job of CX1's may still be running: `bash tools/run_kits.sh CX1_PDBSELF_2 CX1_DEFDTOR_1 CX1_CPTR_1 > kits/run_q8.out`. Check with `pgrep -af run_kits`. Do not start a second copy; let it finish, then read the output.
- First, write a short "CX1b" section in STATE_CX1.md recording where things stand.

## Progress since 09:23
Landed: PDBSELF_1, FWD_1, CODAFREE_1, PDBSELF_3.

Open kits and their rulings:
- **PDBSELF_2:** three targets; in the q8 run. Report it if it passes.
- **DEFDTOR_1:** approved, not rule 3 (owner ruling, EXTRA_RULES 2026-12-19). Each row cites:
  - the PDB compgenx flag (both PDBs show compgen=1 for all 11);
  - that the retail body has no own-vftable store;
  - RELOCATION_MATCH, with gate steps 5, strongdef and link clean;
  - the PDB name and RTTI class.
- **CPTR_1, DELDATA_1:** explicit instantiations from engine/CCountedPointer.h, which are not rule 3. Go ahead.
- **PDBSELF_4:** split it.
  - The Release half (00406df0 plus its caller 00401b80 through engine/CUserProfileManager.h) is reported on its own; re-gate if FILES change.
  - The Draw half (005bc4d8) becomes CX1_INVDRAW_1. Port callers 0061b3c0 and 0072dac0 onto engine/NInventory_CTCInventoryBase.h (hport tool first pass) with the FABLE_RETAIL_CTCINVENTORYBASE_DRAW opt-in, dropping their row-local global-namespace CTCInventoryBase model.
  - Never add a local NInventory::CTCInventoryBase declaration or a reinterpret_cast. If the port can't stay RELOCATION_MATCH after real tries, hold 005bc4d8 with the attempts listed.
- **GFSER_1:** ruling (b) as built. The template body is in engine/CPersistContext.h behind FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY. It covers the 4 rows plus 0x005665B0 (only if that row stays RELOCATION_MATCH), and the CDefIndex default ctor opt-in, citing the store at 0x004E89F7. CX1 was mid-finish: update META, add 005665b0 to the in-flight list, run the reserved check.
- **CODAFREE_2:** rebuild at the tip, since CODAFREE_1 landed under it.
  - Trim STRONGDEF.txt to its non-HEAD lines, plus one summary line per HEAD-debt stand-in (`HEAD debt: <symbol>: <n> pairs, 0 new, 0 clashes`) and the command that regenerates the full list.
  - Keep the full file under $S/p9_cx1/ and note it in the NOTES.
  - Report the group-3 item 00c3c370 as "cleared except 00c3cd00" (00c3cd00 is a hold with its attempts).
- **ANON_2:** drop the duplicate anonymous add in the finish step, noted in the NOTES (the respell_batch fix is logged for later). Both callers must still bind.
- The ~233 vftable-slot ??_G rows stay held ("awaiting rule-3 pilot decision"). Any other strong-to-pick-any home change needs a pilot slot from main, and slot 20 is free.

Then continue CX1's list (groups 2/3, the non-libpk collisions, the libpk block under the rulings in cx1_brief.md) until every item is a reported GATES_PASS kit, cleared at HEAD, or a hold with at least 6 attempts or a ruling.

## Rules (CLAUDE.md applies in full)
- Byte purity; shared headers, not local models; exact PDB names (one PDB set counts as proven); guarded add-only header opt-ins listed in the NOTES; no placeholders.
- Only link-breaking naming is in scope.
- Kit README `## Landing` needs ``- Queue subject: `land: ...` `` (row count from rows.txt) and ``- Body: `...` ``.
- No file over 400 KB in a kit.
- Machine: MCHb also runs. Run one heavy job at a time, nice -n 10, through the gate slot. If disk is under 2 GB, stop heavy work and tell main.

## Hand-back
- For each passing kit, SendMessage "main": `KIT <NAME>: KIT_<NAME>_GATES_PASS`, with path, base, rows, moves and anything beyond a ruling. Then go straight on.
- For a ruling, send one paragraph with options and a recommendation, and keep working.
- Keep STATE_CX1.md current. When done, or when your context is nearly full, update STATE first, then send a final report.
