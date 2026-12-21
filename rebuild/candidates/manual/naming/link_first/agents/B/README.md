# Account B: link-blocking naming, band 0x00900000-0x00BFFFFF (owner, 2026-12-20)

> **Next work (owner, 2026-12-21): `STRONG_BRIEF.md`**, 347 strong-copy rows at any address (`STRONG_LIST.tsv`), before the rest of B_LIST.tsv.

Owner (2026-12-20): "Hand to B but make sure you find a way to merge conflicts correctly", and "basically the merge should end up still
matching retail to confirm it was done right".

Account B is restarted for one job: the link-blocking naming (link-first groups 1-3) in the address band 0x00900000-0x00BFFFFF.
Account A keeps every other address, and A's agents are kept out of B's band (below).

## The one rule that keeps the merge correct: B produces kits, A lands them

B does **not** land anything. B builds and gates kits on its own branch `FullDecomp-B` and commits only the kit folders. A merges B's
branch, copies each kit into its landing queue, and the queue **re-gates every kit at A's HEAD** before it lands. That gate recompiles
each row and grades it against retail (strict), proves the leaf unchanged where it should be, checks every pick-any copy against its home,
and links the owner objects for LNK2005. So nothing reaches `FullDecomp` unless it still matches retail at the moment it lands, whatever
changed on A's side in between. A clean git merge of two landed branches would give a tree no gate ever ran on; this flow never makes one.

What B may commit on `FullDecomp-B` (the allowlist A checks before every merge of B):
- `rebuild/candidates/manual/naming/link_first/agents/B/**` (kit folders under `kits/`, B's STATE file, NAME_FIXES, notes);
- appended lines in `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv`;
- appended entries in `docs/journal/2026-11/COORDINATION_LOG.md`;
- merges of `origin/FullDecomp`.

B never edits `rebuild/src`, `rebuild/include`, `rebuild/tests`, `rebuild/oracles`, `rebuild/build_candidates.ps1`, `README.md`,
`rebuild/COVERAGE.*`, census files or the landing batches. Those change only when A lands B's kit. If A finds anything else in B's diff,
A does not merge and says so in the log.

The two append-only files merge with git's built-in union driver (`.gitattributes` on `FullDecomp`), so both sides' new lines are kept.

## Address list

`B_LIST.tsv` (832 addresses): the open group 1-3 addresses of the band at A's HEAD 1d0d63f7be, minus A's in-flight files, CX1's owned
list, HOLDS.tsv and CX1's holds. Group 1 (collision) 458, group 2 (wrong binding) 367, group 3 (unresolved) 7.

- Group 1 stand-in families span bands: a stand-in spelling such as `?Run@T@@QAEXXZ` also has definers outside the band. A kit of B's
  usually reads "renamed / definers reduced", not "cleared". That is expected.
- A row outside the band may be touched only as a binder / caller / copy row of an in-band self, and only if it is in no A pause file
  (B gets A's in-flight list with each sync, below). Say so in the kit README.
- A's agents read B's list through the pause file `hp_samples/active.txt` and never take those addresses.

## Kit format and rules

Exactly A's link-first kit format and rules. Read, in order:
1. `CLAUDE.md`.
2. `rebuild/candidates/manual/naming/link_first/agents/briefs/lf_brief.md` (kit rules), `plan6_producer_brief.md`, `plan7_brief.md`.
3. `tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/resume2/common_brief.md` (lane brief; its scratch paths are A's).
4. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`, every section from "2026-12-19 night owner decision" to the
   end. Binding.
5. `docs/pipeline/GOTCHAS.md`, the 2026-12-20 lines.

A kit is ready when its `logs/land_check.log` ends in `KIT_<NAME>_GATES_PASS`, FILES.tsv column 6 is fresh against the `FullDecomp` tip
B built on, and the README ends in `## Landing` with a Queue subject and Body. Name kits `B_<FAMILY>_<n>`. No file over 400 KB, no
`_work`, no scratch paths in README or stage.

Rule 3 home changes, the differing-definer rule, header-only kits and the first-three reviews apply to B as to A's agents. Where a rule
says "send to main", B writes a `B->A:` entry in the coordination log and waits for A's answer there.

## Setup on B's side

B needs, besides a clone of `FullDecomp` merged into `FullDecomp-B`:
- **the VC7.1 toolchain under Wine** (`docs/BUILDING.md`, Linux lane: `wine/vc71rtm`, `wine/vc71`, `wine/vc71rtm_vs2003`, `wine/env.sh`).
  Not in the repo and not in A's zip; the owner provides it.
- **Fable.exe** (retail, for grading), the three PDBs and the retail symbol map: not in the repo and not in A's zip; the owner provides
  them. Never commit them.
- **A's cache zip** (`fable_lane_cache_<commit>.zip`, from the owner). It holds the census cache, the orphan cache, the census scripts,
  the link-probe snapshot and BY_ADDRESS2. Unzip it into B's scratch folder, with its supplement
  (`fable_lane_cache_031369_supplement.zip`: gate_slot.sh, an example agent env, empty pause lists) and the symbol map zip
  (`fable_symbol_map_7eefa5473e.zip`, which unzips under `codex_review/` to `codex_review/symbol_map/out_7eefa5473e`; PDB-derived, never commit). Its `STAMP.txt` names the commit the census cache was built
  at. Then, before any gate:
  1. Create the symlink `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad` -> B's scratch folder.
     A's scripts hard-code that path, and the symlink makes them work unchanged.
  2. Bring the census cache to B's HEAD: `python3 census/inv.py <census worktree> <STAMP commit> <B HEAD> census/cache --apply`
     (it deletes entries made stale by source or header changes in between). Then run `census/final.sh` once, or let the gates recompile
     the stale rows. Skipping this makes stale entries read as current, and gate step 6b can then pass wrongly.
  3. The orphan cache needs nothing: its keys are the sha1 of the preprocessed source, flags and toolset, so stale entries are never hit.
- The lane tools are all in the repo (`tools/decomp_pipeline/linux_lane/lane_tools/`); A's agent tools are under
  `link_first/agent_tools/` and in each agent's state folder.

## Sync and reporting

- **At the start of every B session and after every kit:** `git fetch origin FullDecomp && git merge --no-edit FETCH_HEAD`, then push
  `FullDecomp-B`. A kit built on an old tip fails A's FILES freshness check and comes back.
- **When a kit passes:** commit its folder under `kits/`, push, and write one `B->A:` log line (kit, rows, link items, anything for a ruling).
- **A's side:** A merges `origin/FullDecomp-B` only with `coordinator/merge_b.sh` (never a plain merge), after each of its own pieces of work. For each new kit folder,
  A checks the allowlist, copies it to its queue and records it in `SHIPPED.tsv` (queued / landed commit, or the reason it came back). A
  kit that fails A's re-gate goes back to B through the log with the gate's stop line.
- **Retail check after merging:** once a batch of B's kits has landed, A runs a census refresh. The grade counts (RELOCATION_MATCH /
  MATCH / LIBRARY) must not drop, and DIFFER must stay at 1 (0x007E2A60, known). A posts the result in the log.

## When the list is done: ask for more (owner, 2026-12-20)

Owner: "if B finishes all its work correctly, it may request in the coordination log to get more assigned." "Correctly" means:
- every address in B_LIST.tsv is landed, or B has written down why it stays open (a held row, a ruling it waits on);
- every kit B sent has landed through A's queue, or B has fixed and resent the ones that came back;
- A's census refresh after B's last batch shows no grade dropped and DIFFER still 1.
Then B writes one `B->A:` line in `docs/journal/2026-11/COORDINATION_LOG.md` asking for more. A answers there with a new list file under
`agents/B/` (a new band or group), a claim line, and the matching addresses added to A's pause list. B starts nothing new before that answer.
