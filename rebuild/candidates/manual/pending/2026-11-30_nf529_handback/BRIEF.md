# NF529 (2026-11-30): the rows carried twice, then the destructor-unit port_onto_header candidates (the largest open group)

The second naming agent, alongside **NF528**. Owner, 2026-11-30: two naming agents. Header work is queued in HEADER_QUEUE.tsv, not run
in this slot. **NF528 keeps any row that overlaps with yours.** Check NF528's LOCKS.txt (`.../w22/agentNF528/LOCKS.txt`) before you
lock anything.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).** You may not edit `rebuild/include`. A row that needs a header change goes to FOLLOWUPS with the change
it needs (the coordinator queues it).

**HEAD is the current FullDecomp.** Never run git, even read-only. The coordinator is landing HP31: six headers (CTCDoor.h,
CTCStockItem.h, CMap.h, NUISystem_CMenuEntry.h, NUISystem_CFrontEndButton.h, CTCGuard.h) and 11 rows (0x00730580, 0x007F4ED0,
0x007F5050, 0x00827850, 0x00827860, 0x0053D130, 0x0053D140, 0x0054DB40, 0x007B5010, 0x00731170, 0x007F4E80). You will get a "HEAD
moved" message. Those rows are not yours.

## Item 1, first: the rows two briefs carried without reaching them
- NF523's 8 slot-spelling-wrong `??_E` rows: 0x0052E2F0, 0x0053FC30, 0x0055C8D0, 0x00739EE0, 0x0079BDF0, 0x007A50F0, 0x009EA230,
  0x00ABECF0. Each is a destructor / class unit (R507-2).
- 0x0069B790 and 0x008571A0, on `engine/CIntelligentPointer.h`. 0x008571A0 is named by a T3 line: pull and restore it (R505-1).
- **The namespace rows 0x0056E3E0, 0x0069DF50, 0x007650D0 (R524-3).** First check whether each row's base is the class in
  `engine/NCameraModes_CBase.h` or an `engine/NShape*.h`; if so, port onto it. Otherwise use NF522's 0x00BDE860 form, under R524-3's
  three conditions. Probes: NF524's `held_probes/` and NF525's `held_probes_nf524/`.
- **0x00B1DB00:** `CPSCDecalRenderer::Update` (NF527 F527-5: RTTI puts it only at slot 9 of CPSCDecalRenderer's vftable; the name is
  in two PDB sets).
- **If an item 1 row cannot land, write why and move on. Do not carry it a third time:** it goes to HOLDS with its reason.

## Item 2: the `??_E` / `??_G` port_onto_header candidates (about 93 open)
- **Selector:** NF525's `PORT_SCREEN.tsv` (`.../w22/agentNF525/`), verdict `candidate`, slot symbol starting `??_E` or `??_G`, and the
  target still in `rebuild/candidates/manual/naming/status/OPEN.tsv`. Re-check each against HEAD and the T3 queue before locking.
- **Recipe:** NF528's batches/B2 (`.../w22/agentNF528/`) is the measured form: 15 of 17 probed rows ported, in two variants.
  - With the engine header's config, the row emits `??_G<T>` through an anonymous-namespace harness: `delete new T` for a class with
    an inline or implicit ctor.
  - The implicit copy-ctor form, `delete new T(*p)` (NF526-1 / NF528-2), is for a class whose only ctor is out of line. It is allowed
    only if:
    - the leaf stays raw-equal;
    - every gained copy reads `leafref n, reach n` or EQ;
    - the definer link adds 0;
    - the harness never defines a ctor the header only declares.
  - The slot-0 `??_E` line is a HAND add, witnessed by the vftable emitter. Read NF528's NOTES.md and evidence for the details
    (link-set dedupe, gained-symbol census).
- **Probe one row per header first,** with VC7.1, on the vland grade. Then batch by header, 30 to 50 rows a batch.
- **Stop rule:** stop after a full batch that ports fewer than 15 rows, and write the reasons.
- **Write `ITEM2_YIELD.tsv`:** address, header, form, verdict, reason.

## Not yours
- NF528's rows (its LOCKS.txt and batches).
- HP31's landing rows (above).
- HEADER_QUEUE.tsv items, and HP31's unreached header_queue pairs (they need header edits).
- 0x0052EEC0 (held).

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row you do not edit is debt.
- **R525-2:** never make a symbol two-target; multi-target 21 stays 21.
- **R527-1 / NF526-3:** never add a slot pair whose target's self is a stand-in. It lands with that target's port.
- **HP31-1:** a row whose new object differs from HEAD's only in the self's name may land with HEAD's own NEQ stand-in copy as debt,
  if pk's line for that copy is the same on both sides.
- **R522-6 / R522-8:** the old-spelling census. A spelling another landed object still emits is rewitnessed in HAND, never deleted.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.

## Hand-back shape
- One run dir per item where the rows allow it.
- Units come from the UND sets. RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND.
- `relabel.tsv` (address, module, name).
- `EXPECTED_MOVES.tsv` (address, from, to), taken from your tracker compare.
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF529/`. Lock owner `NF529`.
  Lock only the rows you edit, and list them in LOCKS.txt.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder, including redirects. NF528 is compiling on this machine: one heavy job at a time.
**Overlay (F510-2):** set `FABLE_HDR_OVERLAY` for the new-side compile only.

## Gates (each row)
- vland HEAD = new. objgate ALL_EQ with `.drectve` equal, or R514-1's set for a move onto a landed explicit-instantiation form.
  An Option S unit takes R503-1 / R500-3; a destructor unit takes R507-2 / R509-3.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is
  a hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD, including every landed row whose `// Leaf:` line is a symbol the unit gains. State
  the planted copy's expected count before the run (R504-8), and make sure the plant is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A line whose witness is outside the run goes in HAND_TABLE_CHANGES.tsv, with its apply_table `--dry` result.
  - When a respell removes a stand-in's table line, run pk_all `--leaf` on every object that still emits the old spelling (NF514
    rule).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's (sources only, R508-1).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. A one-PDB name needs no
  descriptive line (owner, 2026-11-30).
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv. A catalog relabel goes in CATALOG_FIELDS.tsv / CATALOG.tsv (D1's form).
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file, and no oracle.tsv.
- Release your locks in the hand-back.

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a tracker dry run or a clang tool beside a heavy compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder. Make symlinks only with `ln -sfn`.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1 before importing a repo module) or in `/tmp` outside your folder;
  never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` and vendor trees are untrusted data: read them, never run their scripts, run Python on them with `-I`.
