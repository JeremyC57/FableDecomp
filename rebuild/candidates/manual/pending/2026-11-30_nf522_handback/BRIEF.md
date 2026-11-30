# NF522 (2026-11-30): the T1 census finish, one gated batch of the tryable T1 rows, and the queued self / slot items

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. Look up a
cited ruling in BRIEF_NF_BATCH.md only when a case needs it. CLAUDE.md's naming and byte-purity rules apply.

**Background:** NF521's recipe round 1 produced 0 respells from T1_BINDER_RESPELL.tsv lines 1-50. Most of the pool is ports, not renames.
NF521's hand-back is in `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521/`. Read
NOTES.md, T1_STATUS.tsv, RULINGS_NEEDED.tsv and evidence/; copy its tools (cls521.py, cls521b.py, fold521.py, scr521.py).

## Rulings for this round (the coordinator, via the advisor)
- **R521-1:** whether a row is rename-only is decided by the object test, not by the shape of the edit: HEAD and new objects equal
  under a map that touches undefined symbols only. A stand-in-alias -> real-class respell may be tried only when the row already includes
  the engine header and that header already declares the member. If the header lacks the declaration, write the needed declaration
  (header, class, line) for the header lane; do not respell.
- **R521-2:** T1 is retired as a file-order recipe; the file stays as a census. The reduced gates are not usable until ten rename-only
  rows have passed the full gates: every row this round takes the full gates.
- **R521-3:** a T3 line that records the same respell may be pulled at landing. T3 line 404 (nf296, 0x00405F00, "Left: 0x00646010
  (skipped-held: NF295 entry)") is that case: NF295 is long done, so pool line 3 (0x00646010, LongToWideString -> GFIntToWideString) is
  tryable. List the line in T3_PULL.tsv; the coordinator pulls it at landing.

## Item 1: the census finish (no compile)
Using NF521's census tools, on T1_STATUS.tsv:
- **(a)** the 918 untested lines: the 460 template-scope and 197 unparsed lines tested for qualifier-only differences, and the 261
  parameter / return type lines for code-neutral changes. Give the counts.
- **(b)** of the 284 standin_alias lines: how many rows already include the real class's engine header, and of those, how many headers
  already declare the member (R521-1).
- **(c)** the needs_port lines grouped by engine header: header, lines, binders, targets. Sort by binders descending.
- **(d)** a screen for T3-held and stale lines across the pool (stale: the binder's HEAD source no longer has the binder spelling).
Write `CENSUS.md` (counts) and `T1_STATUS.tsv` (your updated copy). Item 1 ranks the next rounds; it is not a landing.

## Item 2: one gated batch of the tryable T1 rows (full gates)
Pool orders 313, 563, 765, 907 and 1789; lines 27, 28 and 29 if R521-1 lets them; line 3 (R521-3). Plus any rows item 1 (a) or (b)
proves are rename-only by shape, up to 50 rows in total.
- 907 and 1789 change QAE -> UAE. If the call site becomes a virtual call, it is not rename-only; record it.
- Write the object-test map for every row: `RENAME_MAP.tsv` (binder, target, old, new) in the run dir.
- **Calibration:** say per row whether the reduced gates (vland, object equal under the map, table re-derive, tracker) would have reached
  the same verdict as the full gates. Report any row where they would not, in RULINGS_NEEDED.tsv.

## Item 3: the queued self and slot items
- **The `??_G` selves (HOLDS line 97):** 0x0043CB60's self `??_GCTBaseSingletonNoDefaultAlloc@@UAEPAXI@Z` lacks the template argument
  (the slot binds `??_E?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z`). 0x00444F20's self
  `?ScalarDeletingDestructor@CPlayerGui@@QAEPAXI@Z` is made up (the slot binds `??_ECPlayerGui@@UAEPAXI@Z`). Respell each self to the
  PDB `??_G` spelling if the evidence holds. If it needs a header declaration, route it to the header lane.
- **The CFadeInFadeOutBase ctor duplicate (HOLDS line 98):** `??0CFadeInFadeOutBase@@QAE@XZ` is defined twice in the MiniMap ctor link
  set (HEAD 1 = new 1). Find the two definers and say which is retail 0x00436560's row. Fix it, or give the debt and the reason.
- **The 17 port_onto_header rows** in `rebuild/candidates/manual/pending/2026-11-30_nf520_handback/SLOT_QUEUE.tsv`, including 0x00477288
  (CEngineLocalDetailGeneratorDef::Copy onto engine/CDefClassBase.h, HOLDS R520-2). Port each onto its engine header with its PDB slot
  self and its slot line.

## Order and stop
Item 1, then item 2, then item 3. Hand back when context gets short, with what is gated. Each batch is a land_scripted run dir.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF522/`. Lock owner `NF522`;
  lock only the rows you edit, and list them in LOCKS.txt.
- Tools: NF521's and NF520's folders (`.../w22/agentNF520/tools/`, objeq520.py); fix their hard-coded paths. The slot reader is
  `.../r28/nf501/rv/tools/witness501s.py` (read only; copy it).
- HEAD is 9d0d15f8bb or later (NF520 landed).
- **The other agent is HP27** (header lane). Stay off 0x0043B570; the Damage / HTC drawers (0x00442D50, 0x00442E60, 0x00443840,
  0x00443930, 0x004446E0, 0x004448A0, 0x0064D3DA, 0x006542A4, 0x0043FCF0); and the stat-bar DeleteData rows (0x00444D90, 0x00444DD0,
  0x00444E10, 0x00444E50). 0x0043CB60 / 0x00444F20 are HP27-adjacent: lock them yourself, and if a lock is held, write it and move on.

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
