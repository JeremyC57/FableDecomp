# NF493 (2026-11-29): apply NF492's proven name fixes

Read only:
- the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md` and its rulings from
  "NF487 (2026-11-29" to the end (incl. the r449d strict check, R491-x);
- `input/NAME_FIXES.tsv`, `input/RESEARCH.tsv` and `input/NOTES.md` (NF492's research, with its control in `input/CONTROL.tsv`);
- `input/NF491_NOTES.md` (the unit tools; they are copied to `input/nf491_tools/`). Fix the hard-coded `agentNF491` paths first.
- `tools/decomp_pipeline/linux_lane/lane_tools/unit_fix.py` and `land_scripted.py` docstrings, and docs/pipeline/GOTCHAS.md only by grep;
- CLAUDE.md's naming rules: two sources, exact PDB spelling, one address one name, best-guess names registered in
  rebuild/oracles/descriptive_names.tsv.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF493/`, lock owner `NF493`.
The other agent is C31W (Codex pass 31 wave 2, lock owner C31W). Stay off every lock you do not hold, recompute before each batch, and stay
off the 49 rows reserved CODEX31 (`rebuild/candidates/manual/pending/2026-11-28_codex_pass31/RESERVED.tsv`). The symbol caches were reset
after the Codex header landing (84 changed + 17 new headers): build a fresh one in your folder.

## Work
1. **The 37 PROVEN lines in NAME_FIXES.tsv.** Each address gets its correct symbol. That means the self (where the address has a landed
   row) plus every landed caller of each wrong spelling, as one unit, with a compiled census. One address, one name: where the
   correct symbol is now spelled at a losing address (RESEARCH.tsv: the 19 rows where another address owns the name), that losing address
   must stop spelling it in the same batch:
   - it takes its own proven name where RESEARCH has one;
   - otherwise it takes a best-guess name in retail's style for its class and module. Register that in descriptive_names.tsv with its
     basis (DESCRIPTIVE.tsv in your hand-back).
2. **Catalog relabels** (auto-re-candidates.tsv / functions.tsv / build_candidates.ps1 Module) go in `CATALOG.tsv` for the coordinator.
   Do not edit those files.
3. **Do not do these:**
   - The LEAN items (005836d2, 006bb1e0, 0095a3c0, 0095a410, 009a73b0) are best-guess candidates only: list them, do not land them.
   - The 0x0095A3B0..0x0095A420 four-way catalog split is an owner item: list it.

## Gates (each row)
These are NF491's gates:
- vland HEAD = new at one path, and objgate ALL_EQ with `.drectve` equal (no byte change);
- name_gate no worse, with each self graded against its NEW symbol;
- pk, a /FORCE link, xrcheck / xr2;
- a compiled census of every old spelling: NONE outside the unit;
- a new-name census: no other definer;
- **the r449d strict check** (LANDVERIFY_STRICT_HEADERS=1 on HEAD and on new; PASS -> HEADER_POLICY is a hold).

Never write `; target` in a RESULTS reason unless the row is a binder. No header changes; a fix that needs one goes to HEADER_EDITS.tsv.

## Hand-back
- land_scripted.py run dirs under batches/<n>/: rows/, orig/, tests/, head/payload.json, RESULTS.tsv, SELF_SYMBOLS.tsv, UNITS.tsv,
  TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, evidence/.
- Batches hold at most 50 rows each, and no target or table line is shared between batches.
- Also hand back CATALOG.tsv, DESCRIPTIVE.tsv, HEADER_EDITS.tsv and NOTES.md.
- No retail or donor byte dumps in any file.

Rules: one heavy compile job at a time; census compiles take no locks; never run git; never write under /home/user/FableDecomp.
