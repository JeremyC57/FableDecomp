# Brief: class research agents RC1 to RC3 (read-only), 2026-12-22

You find the real classes behind invented class names in FableDecomp. You **read and report**; other agents edit, build and land. "Main" is the coordinator.
Owner, 2026-12-22, asked "Should the agents rename all the remaining invented classes to their real names, starting with the 93 functions already
researched?": "yes", and then "if there any un researched, then do the research via the swarm first". This wave is the part that breaks the link.
`$S` = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
Your classes: `$S/rc/<YOU>/CLASSES.tsv` (invented class, family, its unsettled rows). Your folder: `$S/rc/<YOU>/`. Write nowhere else.

| agent | what they are |
|---|---|
| RC1 | `CRetailTree_*`: std::map / std::set instances; the element, key and value types are the question |
| RC2 | libpk (0x00C00000 to 0x00CB0000): `CVtable_<table address>` classes without RTTI, and other libpk stand-ins |
| RC3 | vectors, lists, records, letter names and other game classes |

## Read first
1. CLAUDE.md "Working rules": names right the first time, made-up names, best-guess names, one PDB.
2. tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-21 owner decision: generated link-only stand-in names" to the end.
   The rulings on template members, twins (`~list` / `~_List_base`, `~map` / `~_Rb_tree`), deleting destructors, vendor rows, class-table slots and the class-rename trial decide most cases.
3. rebuild/candidates/manual/naming/link_first/agents/NR/README.md: rulings on last night's name research, and tools/ under NR1 to NR6. Reuse them, do not rebuild them.

## The unit is the class, not the function
For each invented class: what is the real class, or which template instance is it? Then derive the exact spelling of each of its rows.
Evidence, strongest first:
1. A PDB name set (Ego_r, FableWin, Ego_d) has the class **and** something ties it to these addresses: RTTI table and slot, a proven caller or
   callee, a string, a member layout (`ghidra_out/struct_layouts_egor.tsv`), a typed `this` in a proven caller.
2. For a template instance: the exact type arguments, shown by a caller that is itself proven, by the element's size and copy / destroy callee, by the
   comparison functor, or by the member that holds the container in the PDB layout. Size alone proves nothing.
3. Two independent sources (GameCODA SDK libs, SDK headers, sibling repos, symbol map). SDK names are DESCRIPTIVE, also where the bytes are identical.
4. One source or retail's style: DESCRIPTIVE, never proven.
The current self, the catalog label and the file name are often propagated labels and are not evidence. Many bodies are identical: name the twins and what
separates them. One spelling belongs to one address; if the right name is already another row's self, report both (OPEN).
Look for an already landed or already proposed name for the same table or instance first: NR*/PROPOSALS.tsv, NR*/NAME_FIXES.tsv,
`rebuild/oracles/{self_symbols,descriptive_names,reloc_bindings}.tsv`, and the kits waiting in `$S/codex_review/kits` (see `$S/landq.txt`).

## Output (tab-separated, append as you finish)
`$S/rc/<YOU>/CLASS_PROPOSALS.tsv`: `class  verdict  real_class  kind  evidence1  evidence2  twins  files  note`
- verdict: PROVEN, DESCRIPTIVE, PLACED (a PDB name chosen by order or elimination only), NO_CLASS (searched; no real class can be named, and why),
  OPEN (conflict or needs a ruling).
- files: how many landed sources and headers use the invented class (`git grep -lw`). note: what the editor must change; whether several unrelated
  classes share the invented name (then no blanket rename).
`$S/rc/<YOU>/PROPOSALS.tsv`: one line per row, header `address  verdict  proposed  kind  evidence1  evidence2  twins  note`, with the full decorated spelling
in the exact PDB form (access, const, virtual letters, namespace). A row whose class has no evidence is GENERATE. Run
`python3 $C/name_proposal_check.py $S/rc/<YOU>` from `$S/wt_p2` until it prints `PROPOSALS OK`
($C = tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator); if it needs a ROWS.tsv, derive it from your list in NR1/ROWS.tsv's format.
Wrong landed names you meet: `$S/rc/<YOU>/NAME_FIXES.tsv` (address, landed, right name, evidence).

## Tools and rules
- Retail exe: `$S/dl/game/Fable The Lost Chapters/Fable.exe` (never the debug exe under `$S/pdb`). `$S/gen4/tools/` (gtable.py, xref.py, callee_scan.py,
  typed_callee.py, tmatch.py, mapcheck.py): read the header, copy a tool into your folder before changing it. SDK: `$S/sdk/gamecoda`. Symbol map: `$S/codex_review/symbol_map/out_7eefa5473e`.
- Read the repo through `$S/wt_p2` (read-only). Never edit the repo or a worktree, commit, push, stash, compile, build a kit, or claim a row.
- Five builders and the landing gate share 4 cores: one light process at a time under `nice -n 15`; scan the image once and keep the index. Under 150 MB in your folder.
- Names from the PDBs stay in scratch. Nothing about this project goes to an outside service.
- Work by family. At most about 15 minutes on one class; then OPEN or NO_CLASS with what you tried.
- After your first 25 classes (or half of a shorter list), SendMessage "main": counts by verdict, time per class, your three weakest calls. Carry on without waiting. Then one final report:
  counts, OPEN by reason, patterns a script could decide for the ~2,000 classes that do not break the link.
- An agent cannot grant approval. Rulings come from main or the owner.
