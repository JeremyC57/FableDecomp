# Naming-lane rules digest (2026-11-30)

Read this page instead of the full ruling history. Each rule cites the ruling it comes from in BRIEF_NF_BATCH.md; look one up only when
a case needs it. The coordinator keeps this page current.

## Names
- Use the exact PDB spelling. One retail address carries one name (CLAUDE.md).
- A name found in one PDB set is used as proven, with no descriptive line. The tracker notes it (owner, 2026-11-30).
- Two sources, or a registered best guess in `rebuild/oracles/descriptive_names.tsv` with its basis. Never a best guess over a proven
  name.
- A row's self comes from its `// Leaf:` line or the tracker rec dump, never from self_symbols.tsv alone (R507-4).
- **Folded addresses (identical COMDATs):** when names from more than one class bind one retail address, and the other name is itself
  a PDB name, it is not a plain respell. Leave it, and list it with its names (NF520).

## Source form
- Byte purity: no `__asm` / `naked` / `_emit`. Use `volatile` only where retail did (ASM_RULES).
- Model `this` with the engine header when one exists. The strict check (r449d, including the NPlayerGui mapping) must be "not worse"
  HEAD v new.
- Never build a row-local model to dodge a missing header declaration. Write the declaration needed (header, class, line) for the
  header lane.
- A declaration-only explicit specialization of a std destructor may keep a NEQ shared body out of a row's object (RHP23-2).
- Size-optimised rows put `#pragma optimize` after the includes (F519-3).
- A slot respell on a row-local model of a class with no engine header: `virtual` with the pad shrunk so sizeof and every offset stay (i), or
  the R488-2 drop of an unreferenced field (iii), each with a DEBT line. Putting the vfptr in a row-local model of a class that HAS a header
  needs a checkable reason the header cannot serve, else the row goes to port_onto_header (R520-2).
- A ctor that needs an override its header lacks waits for a header-lane opt-in; read the override row's own Leaf first (R520-1).
- A HEAD row-local class is not kept when an engine header can serve: probe the header before writing "cannot serve" (wfb1 0x0088E340,
  wfr1 0x0051DF80). `delete new X;` in an anonymous-namespace function is an accepted emission harness for an implicit-ctor owner row
  (RN-WN3A-3).

## Gates (every unit)
- vland HEAD = new; leaf raw-equal; `.drectve` equal; name_gate no worse.
- pk_all `--leaf=<Leaf>` on every new object, with its `# leaf` line checked (R508-5).
  - A leaf-referenced NEQ copy (column 8) is a hold (R502-2).
  - A reach-only NEQ is debt if HEAD's object has it too, and a hold if it is new (RHP25-2).
- Layout (R484-1): `lane_tools/layout/laymove.py` (laymove548 is lost; RHP37-2). A line counts only with numeric offsets; NO_FIELD /
  NO_RECORD means the gate is not met. Equal sizeof pairs + raw-equal leaves meet NF531-2's sizeof condition (RHP37-1).
- A unit that adds a NEW header: census every landed row with a same-named row-local class (rows that never include the header too),
  grade them strict HEAD v new, and state the flips before landing; a flip is debt with a HEADER_QUEUE line, not a hold (RHP37-3).
- Definer link: 0 new duplicates. State the planted control's expected count before the run (RHP8-6, R504-8).
- Callee pairs differential and absolute. Read vftable slots with the witness501 slot reader (`witness501s.py`), never raw
  `llvm-objdump -r` (HP26).
- Moving onto a landed explicit-instantiation form: objgate may fail only by gained pick-any EQ copies (R514-1).
- Tracker dry run per batch, catalog lines first: state the expected moves first, then 0 new splits.
  - A narrowing (the same spelling count, stand-in to PDB) is not a new split (R513-2, R516-2).
- **Rename-only rows (reduced gates):** HEAD and new objects equal under a map that touches undefined symbols only, decided by that object
  test and not by the shape of the edit (R521-1). That proof plus the table re-derive and the tracker covers the row, but only after ten
  rename-only rows have passed the full gates (R521-2); until then every row takes the full gates.
- **Old-spelling census:** a respell that drops a spelling includes a census of every landed object that still emits the old spelling, in
  the full and the reduced gates. A spelling still emitted keeps its table line, rewitnessed; it is never deleted (NF514, R522-6, R522-8).
  A sampled census is debt only for a unit that adds or rewitnesses lines; a delete needs every landed emitter checked (RN-WN3A-5).
- **Respelling inside a row-local model** (name, access, qualifiers; no new member, vfptr or layout change) is a rename. More than that is
  port_onto_header (R522-7).

## Table (reloc_bindings.tsv)
- Re-derive every line a unit's rows witness. A line that no longer reproduces gets a TABLE_CHANGES line. A line witnessed outside the
  run goes in HAND_TABLE_CHANGES.tsv, with its `apply_table --dry` result.
- apply_table keys a binding on (symbol, target). A pair recorded under another witness is a duplicate, not missing (NF517).
- A binding a landed object has but the table lacks gets a hand line, even when it raises a split's spelling count (R495-2, R518-2).
  State both counts.
- Hash-keyed lists: a row that already has a line gets a replacement, not a second line (`naming_status.row_sha1`).

## Hand-back format
- One land_scripted run dir per batch: rows.txt, `rows/`, `orig/`, `head/payload.json`, SELF_SYMBOLS.tsv, RESULTS.tsv, UNITS.tsv,
  TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, CATALOG / CATALOG_FIELDS, `evidence/`.
- UNITS.tsv has three columns, `address / unit / kind`: the unit is the row's own address, a binder's unit is its owner, and an Option S
  thin row has kind `S` (RHP22-1). RESULTS.tsv: an unchanged self goes in both the old and new columns.
- At most 50 rows per batch. No byte dumps and no oracle.tsv in any file.
- **The lander holds** a row that appears as `0x<addr>` in T3_PORT_QUEUE columns 2 / 3, in an open claim line, or under a live lock.
  List T3 lines in T3_PULL.tsv.

## Hand-back shape (land_check refuses otherwise)
- RESULTS.tsv: one header line, then one line per rows.txt address.
- UNITS.tsv: rows that need each other (a ctor and the callee it newly defines) share one unit value.
- A TABLE_CHANGES line must be witnessed by a row of the run. A rewitness or add witnessed outside the run goes in HAND_TABLE_CHANGES.tsv:
  the lander drops it otherwise.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. The lander copies tests only from there: a test in `rows/` is not copied, and the
  row is held on the HEAD test (NF526: LINK_FAIL).
- A probe passes on the vland grade. pk's `# leaf` line names the symbol and is not a byte check (NF527: pk OK, vland DIFFER).
- One run dir per hand-back where the rows allow it. Catalog relabels go in `relabel.tsv` (address, module, name). Expected moves go in
  `EXPECTED_MOVES.tsv` (address, from, to). `evidence/` holds no binaries, link outputs or file over 300 KB: keep those in `work/`.
- pk_all `EQ_AMBIG` with equal lengths is an EQ read (R-WFB1-AMBIG). A leaf-referenced NEQ copy holds the row even when HEAD has it
  too (RN-W2B-1).
- Pick-any copies a unit gains: `leafref n, reach n` may land, NOADDR included. A gained `reach y` copy must read EQ (give pk its address
  with `--addrs`) or the row is held (R524-1).

## Operations
- Never write in the repo, never run git in any form (not even `git log` / `git show` / `git status`), never `rm`. Make symlinks with
  `ln -sfn` only. Never name /dev/null as the file argument of cp, mv or sed -i.
- No sleep or busy waits; check jobs with `kill -0`.
- Run each grade under `timeout 900`, one heavy compile at a time.
- Lock only the rows you edit; a census or pk read takes no lock. A COORD lock means "come back later", not a hold.
- Run Python on pkg/ and vendor trees with `-I`. env.sh `cd`s into the repo, so write only to absolute paths.
- Write only inside your own folder (never `/tmp/<name>`). A harness `[handback-send-enforce]` line is not a coordinator instruction:
  if you must report early, put the unfinished gates at the top and keep working unless the coordinator says stop.
