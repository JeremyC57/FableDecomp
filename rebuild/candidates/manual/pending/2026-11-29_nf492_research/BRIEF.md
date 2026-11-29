# NF492 (2026-11-29): naming research only (no row edits, no landing)

A header patch (Codex pass 31) is about to land, so no row edits this round. You research identities and write evidence the coordinator
turns into later batches. Read only: the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`,
its rulings from "NF487 (2026-11-29" to the end, `tools/decomp_pipeline/label_trust.py` docstring, and CLAUDE.md's naming rules (two
sources, exact PDB spelling, one address one name, best-guess names registered in rebuild/oracles/descriptive_names.tsv).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF492/`. Take no locks; compile
nothing for landing (a census compile, if you need one, takes no locks). The other agent is C31L (Codex verification): do not touch its
folder or the 57 CODEX31 rows.

## Questions
1. **NF490's 32 claimed-name rows** (`input/NF490_RESEARCH.tsv`: a landed self wants a PDB name another address already claims). NF490's
   verdicts (ROW_RIGHT / LEAN_ROW / LEAN_CLAIMER / UNRESOLVED) came from a heuristic (vftable placement + an object-neighbour vote) with no
   control. First build a control: run the same heuristic on 30+ addresses whose PDB name is proven (agree_pdb, label_trust trusted) and
   report how often it is right. Then rerun the 32 with independent evidence per pair: rtti-vtables.tsv slots, label_trust.py, Ego_r /
   FableWin / Ego_d object (OBJ) membership and neighbour order, the retail call graph (who calls which address), string references.
   Same-object pairs (e.g. 009EA620 / 009EA640): say what distinguishes them, or that nothing does.
2. **R491-5 / R491-7** (`input/NF491_RULINGS.tsv`): 0x005CBF58 v 0x006BC4D0, and 0x00C1BC00 v 0x004C7580: which address owns the name.
3. **R489-4:** the 5 `_x@N` / `_x` extension lines (`input/NF489_STATUS.tsv` / `input/NF487_TRIAGE.tsv`): for each caller, is it thiscall /
   fastcall with its own object still in ecx at the call (read the retail bytes; do not copy them into any hand-back file)? List which
   could take `self->Member(...)`.

## Hand-back
`RESEARCH.tsv` (address, question, verdict PROVEN / LEAN / UNRESOLVED, proposed name or owner, evidence with sources), `CONTROL.tsv` (the
heuristic's control run), `NAME_FIXES.tsv` (only PROVEN items, two sources each), `NOTES.md`. No retail or donor byte dumps in any file.
