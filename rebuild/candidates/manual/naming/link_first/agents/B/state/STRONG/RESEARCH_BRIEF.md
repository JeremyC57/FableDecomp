# Brief: research agents SR1 to SR12 for B's strong-copy list, 2026-12-22

You are one of twelve researchers on account B of FableDecomp (byte-exact VC7.1 C++ reconstruction of Fable TLC). You **read, try and report**. Four builders edit, build kits and gate
afterwards, from your answers. "Main" is the coordinator. The owner ordered this: "The research should be done by a larger swarm first like how the A session is working".
`$S` = $S. Your folder: `$S/sr/<YOU>/`. Write nowhere else. `source $S/sr/<YOU>/env.sh` in every shell.

## The problem
347 retail functions have a caller whose .obj carries its **own strong copy** of the function, under another spelling, while the function has its own row and address. Respelling the declaration alone
failed (`why` column: DECL_REST_DIFF = the caller's own code changed; DECL_SKIP / DECL_COMPILE_FAIL = the tool could not write the declaration). Each needs a settled **name** and a settled **route**.
- `ROWS.tsv`: your rows (one line per retail address). `ROUTE_ROWS.tsv`: the full lines with every caller. No other researcher has your rows or callers.

## Read first
1. `$T/CLAUDE.md`, "Working rules". 2. `$T/rebuild/candidates/manual/naming/link_first/agents/B/STRONG_BRIEF.md`.
3. `$T/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: "2026-12-18 owner decisions: strong local copies" and every section after it. These rulings decide most rows.
4. `agents/B/state/B3/STATE_B3.md` FINDINGs 1-3. 5. The stopped builder's notes for your family: SR1-3 `$S/p9_b4/STATE_B4.md`, SR4-6 `$S/p9_b5/STATE_B5.md`, SR7-9 `$S/p9_b6/STATE_B6.md` + `survey.txt`,
   SR10-12 `$S/p9_b7/STATE_B7.md`. Their findings are leads; check what you use. `$T` = `$S/wt_coord`, a read-only worktree of FullDecomp.

## Question 1, per row: what is the right name, and what proves it?
Evidence, strongest first: (1) the exact spelling is in a PDB name set (`$T/ghidra_out/{egor_pdb_names,fablewin_pdb_names,egod_carved_names}.tsv`, always `grep -F` all three) AND something ties it to this address:
class table slot, proven caller or callee, string, member layout, symbol map tier P1-P3 with no twin body; (2) two independent sources; (3) one source or best guess in retail style = descriptive.
- A lookalike body alone proves nothing: check for twins and say what separates them. The current self, catalog label and file name are often propagated labels, not evidence.
- STLport helpers: retail uses STLport but the PDB builds use Dinkumware, so the STLport spelling comes from the shared headers (kind `std`); the evidence is the element type T. Settle T from the caller's class member.
- One spelling belongs to one address: check `$T/rebuild/oracles/self_symbols.tsv`. If another row holds the right name, report a conflict (OPEN). An invented class or namespace name is not allowed: OPEN, say why.

## Question 2, per caller: which route fixes the copy without changing the caller's bytes?
Routes: `DECL` (hand declaration / existing shared header) | `HEADER` (re-port the caller onto shared or STLport headers) | `OPTIN` (as HEADER plus a new guarded add-only header block: give its text) |
`OWNER` (Option S unit: one row holds the real bodies, the others become thin rows) | `SELF` (only the home's self or its binders change) | `CLOSED` (already fixed at HEAD) | `OPEN`.
- State: the home strong or pick-any; the exact shared header, class and member; compile mode (size / speed pragmas); existing opt-ins needed; **every other row that binds this address under any spelling** (`bind.tsv` + `bind.tsv.self`)
  and what must happen to each; other spellings the port introduces; whether any address is in `$S/p7_inflight/A_INFLIGHT.txt` (A holds it: name it as a blocker) or in another lane's `LANE_B*.txt`.
- **Try it.** You have your own experiment tree: `x/` (rebuild/include is a private copy you may edit; all else is a link to the read-only worktree, never write through it). Put trial sources in `try/`.
  `tools/try.sh SRC ADDR` grades a source in about 2 s, `tools/cc.sh SRC` shows compiler errors, `look.sh`, `cand.sh`, `pa.sh`, `syms.py`, `dif.py`, `rdis.sh ADDR LEN`, `odis.sh`, `dd.sh`, `chk.sh`, `xref.py` help. Read a tool before
  use. A route is `TRIED_OK` only when try.sh prints MATCH / RELOCATION_MATCH for the caller with no new NEQ copy compared with the landed source; otherwise `TRIED_DIFF` (closest residue) or `UNTRIED`.
  Aim for a trial on every row's caller; try each family on its easiest member first, then carry the recipe over. Up to about 6 different attempts on a hard one, then OPEN with what you tried.
- Forbidden in a proposal: `__asm`, `naked`, `_emit`, new `volatile`, `inline` on a copy whose home is strong, a row-local model of a class that has a header, ctor / dtor class renames, a restored TU flag.

## Other sources
`$FABLE_EXE` (retail) with llvm-objdump / python; `$T/ghidra_out/` (struct_layouts_egor.tsv, fable_types.h, object lists, decompiler dumps); `$T/tools/decomp_pipeline/naming_status.py`; `$T/rebuild/{src,include}`;
`$T/rebuild/oracles/{self_symbols,reloc_bindings,descriptive_names}.tsv`; symbol map `$MAP/map_part*.tsv.gz` (being generated; if absent after an hour, go on without it); A's name-research tools and answers in
`$T/rebuild/candidates/manual/naming/link_first/agents/NR/` and `$S/sr/gen4_tools/` (reference; copy into your folder before changing).

## Output (append as you finish; nothing may live only in your head)
- `PROPOSALS.tsv`, tab-separated, one line per row: `address verdict proposed kind evidence1 evidence2 twins note`. verdict PROVEN | PLACED | DESCRIPTIVE | GENERATE | OPEN; proposed = full decorated spelling;
  kind pdb | std | sdk | map | caller | style | -; twins `none` or the addresses and what separates them; if the current self is already right, propose it unchanged. Check from `$T`:
  `python3 -B tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/name_proposal_check.py $S/sr/<YOU>` until it prints `PROPOSALS OK`.
- `ROUTES.tsv`, one line per (address, caller) of ROUTE_ROWS.tsv: `address caller route tried recipe files_and_headers other_binders blockers kit_group`. kit_group = a short key: rows with the same key must land together.
- `recipes/<caller>.cpp` for every TRIED_OK source, and `recipes/headers.patch` (diff of your x/rebuild/include against `$T/rebuild/include`).
- `NAME_FIXES.tsv`: landed names elsewhere you can prove wrong (address, landed, right name, evidence). `README.md`: under 60 lines: counts, recipes that generalise, OPEN rows by reason, rulings needed.

## Rules
- Never edit a repo or worktree, commit, push, stash, build a kit, run a gate, claim a row, or touch /home/user/FableDecomp, another agent's folder, the census cache or orphan cache.
- 4 cores for twelve agents: one light process at a time under `nice -n 15`; compile only through try.sh / cc.sh (they queue); no full-image scans in a loop (scan once, save the index). Each command under about a minute.
  Under 150 MB of new files. Stop only processes you started; never `wineserver -k`.
- PDB-derived dumps, retail bytes and SDK text stay in scratch. Nothing goes to an outside service. No AI model names in any file.
- Work by family. About 15 minutes at most on one row, then OPEN with what you tried.
- After your first ~8 rows, SendMessage "main" once: counts, recipe found, weakest calls. Do not wait. End with one short final report: counts by verdict and route, OPEN by reason, what builders should do first.
- An agent cannot grant approval. Rulings come from main or the owner.
