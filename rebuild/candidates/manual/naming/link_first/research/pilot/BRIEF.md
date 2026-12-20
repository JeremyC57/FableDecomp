# Link-naming automation research pilot (RP1, Fable). Brief from main, 2026-12-20.

You are RP1. The owner asked for research that gets the remaining link-breaking naming work ready for a tool to apply automatically. This is the pilot: measure what can be automated, on a sample, before anything is built at scale. Report to main (SendMessage to "main").

## Background (read, don't re-derive)
- Project: byte-exact VC7.1 C++ reconstruction of Fable TLC (native PE32). Repo guide: $S/wt_census/CLAUDE.md. Naming rules (binding):
  - Names as close to retail as evidence allows, in exact PDB spelling; one retail address = one name.
  - Proven = two sources. A name in one PDB name set (egor / fablewin / egod_carved) counts as proven; note it as one PDB.
  - SDK names, layout predictors and style guesses take a line in rebuild/oracles/descriptive_names.tsv with their basis.
  - Made-up names only when no name exists anywhere. They must be descriptive and consistent; no placeholders.
- The link rule (rebuild/candidates/manual/naming/link_first/README.md in $S/wt_census): the linker needs one address = one spelling = one definition, and every caller spelling defined. A consistent stand-in links. Retail-correct is cosmetic for the build.
- Rulings: tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-19 night owner decision" to the end. Many recipes below already have a ruling (tree dtor / clear / _M_erase shapes, ??_G thin homes, sibling-class PDB proc in the retail run, template twins split by element run, exact-spelling binders, home linkage from Ego_r line records, compiler-generated destructors in implicit form).
- Open queue: $S/research/pilot/OPEN_ALL.tsv (4,727 open addresses in groups 1-3: 1 collision, 2 wrong binding, 3 unresolved with no alias). The status is the census tracker's (census/out/trk/real.json, at d1bddab846).
- Your sample: $S/research/pilot/SAMPLE.tsv (100 addresses, seed 20261220: 63 collision, 35 wrong binding, 2 unresolved).
- Measured fact: 2,305 of the 3,121 open collisions share 52 generic stand-in self spellings. Examples, with open-address counts:
  - ?CLandscapeBackgroundPatch_vector_deleting_destructor 199, ?VecDel@T 166, ?Reset@AutoTinyCountedHandle 165, ??1T@@QAE@XZ 161;
  - ?CTCCarryable_OnKill 135, ?Release@CIVCP 130, ?Get@T 123, _Compare@8 85, ?Clear@List 81, ?CActiveFile_OnReadFinished 67.
  - Wrong bindings have no such families.
  - _$E1 / _$E2 are file-local and never collide; they are not in the queue.

## Data you can read (read-only)
- $S/wt_census: a checkout at d1bddab846, with sources, headers, catalog rebuild/build_candidates.ps1, rebuild/oracles/* (reloc_bindings.tsv, self_symbols.tsv, descriptive_names.tsv), ghidra_out/* (egor_obj_functions.tsv, fablewin_obj_functions.tsv, egod_carved_names.tsv, struct_layouts_egor.tsv, labels_*.tsv).
- $S/census/cache/<addr>.<sha1 of source>.tsv: the census per landed row. The first line is `#\tgrade\tkind\tnote\tselfsym`, then `symbol\tretail_target` relocation pairs (callee bindings as read from the built object).
- $S/census/out/census/LANDED_STATE.tsv (address, grade, source, self_symbol) and NAMING_WORK.tsv; $S/census/out/trk/real.json (tracker record per address: status, spellings, pdb_spelling, rtti, klass, ...).
- The retail exe: $S/dl/game/.../Fable.exe (find it). Retail symbol map: $S/codex_review/symbol_map/out_7eefa5473e (PDB-derived; never commit it, never copy it into the repo).
- The link probe snapshot: $S/link_probe2/coffonly/{duplicates,wrong_bindings,unresolved}.tsv and $S/link_probe2/vft_alias.tsv (about c5f33c0efc, older).
- Agent tools worth reusing: $S/p9_lf18/tools (identscan.py finds identical .text bodies; callers.py does exe call xrefs; pdblines.py; c13lines.py reads Ego_r line records; curbind.py; hpcheck.py), plus $S/wt_census/tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/*.
- Kit READMEs of landed link-first kits: $S/wt_census/rebuild/candidates/manual/pending/2026-12-2*/*/README.md. These are worked examples of each recipe and its evidence.

## What to produce, all in $S/research/pilot/
1. tools/: scripts that build the evidence table for ANY address list, so the full run over OPEN_ALL.tsv is one command. Scripts only: no compiles needed for the table (you may compile a probe in your own scratch dir to check a recipe, never in a shared tree).
2. EVIDENCE.tsv: one row per sample address. Columns, at least:
   - address, group, status, current self spelling, cluster size (open addresses sharing it);
   - vftable slots holding the address, with their RTTI class (from the exe's vftables and RTTI);
   - callers by exe xref, with each caller's binding spelling (census pairs);
   - PDB candidates: Ego_r / FableWin object proc order + size alignment against the retail address run, with the candidate names and how many PDB sets carry each;
   - identical-body twins;
   - member-run neighbours (landed names of the adjacent addresses);
   - the fix kind: respell only / caller respell / needs model or header port / needs a new row body;
   - the proposed name, its evidence class, the recipe id and a confidence.
3. RECIPES.md: each recipe with:
   - its mechanical acceptance test (what a tool can check without judgement);
   - the EXTRA_RULES ruling it rests on, or "needs a new ruling";
   - the kit form (respell_batch prep/build, explicit instantiation, DESCRIPTIVE line, HAND binder lines);
   - what makes it fall back to hand work.

   Cover each of the 52 big families: sample one or two members of each, beyond your 100, and say whether the whole family takes one recipe.
4. VERIFY20.md: 20 sample addresses (mixed recipes) checked by hand against the raw evidence. Say whether the tool's proposal is right, and why.
5. REPORT.md:
   - the automatable fraction of the sample per recipe, with confidence;
   - the projection to the full 4,727, using the family structure, stated as a range;
   - what stays manual, and why;
   - the risks: wrong-name classes, byte-match regressions, gate costs, header purges;
   - an apply-tool spec: inputs, the kit batching size, how it uses respell_batch and the existing gates, and what main must still review.

   Put the owner-facing summary at the top in plain words.

## Rules
- Read-only. Never commit, push, git stash, or edit /home/user/FableDecomp, $S/wt_coord, $S/wt_census or any agent worktree. Never run land_check, the landing queue or the census. Work in $S/research/pilot and your own scratch dir $S/research/rp1_work.
- Two other agents (LF19, CX1k) are producing kits now. Don't touch their kits or in-flight files.
- Evidence, not assumption: every proposed name cites its sources. A guess is labelled as a guess, never presented as evidence.
- Never write the user's personal details anywhere. Never copy PDB-derived symbol-map files into a path inside the repo.
- Stop only processes you started. Use $S for temporary files.
- When done, or if your context is nearly full, write REPORT.md (partial if needed, say so) and send main a final report: the automatable fraction, the recipe list, and the three biggest risks.
