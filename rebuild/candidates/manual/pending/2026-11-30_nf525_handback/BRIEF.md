# NF525 (2026-11-30): finish NF524's I2 / I3, then port_onto_header as a recipe, then the namespace rows

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page; it now carries the hand-back
shape rules) and follow it. **Every row takes the full gates (R521-2).**

**HEAD is ad0345b2c6.** Never run git, even read-only. The working tree is HEAD. The coordinator is landing HP29 (the CIntelligentPointer
`??_G` rows, Def GetSizeofClass, 0x0082A460, 0x00BE8920), then NF524's I1 (14 port_onto_header rows). You will get "HEAD moved" messages.

NF524's hand-back: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524/` (NOTES.md,
ITEM1_YIELD.tsv, RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, batches/I2, batches/I3, tools/).

## Item 1: finish I2 and I3
Copy NF524's run dirs into your folder. Do not edit theirs. NF524's I3 census chain may still be running in its folder: check it with
`kill -0` on its pid (`work/rs_I3`), and do not start a second one. Re-check orig/ against HEAD, because HEAD has moved since NF524
gated.
- **I2:**
  - the slot read of emitter 0x00558EC0 for OnHovered and OnDeactivate;
  - the definer link and the tracker run;
  - all of 0x0043CB60's destructor-unit gates (R507-2 / R509-3): fresh 0x0043B570 and 0x0043A570 objects checked for a
    `??_G<CPlayerGui>` copy, the `??_7` / `??_G` definer sets with a plant that actually tests the self, and the slot read.
  - **R524-2:** the table keys on (symbol, target). Delete `??_7CTBaseSingletonNoDefaultAlloc@@6B@ 01231720` unless a landed object
    still binds that spelling to 0x01231720. Read the pair's target in 0x004B6AA0 and 0x009A6B70 with the slot reader. If either resolves
    to 0x01231720, rewitness to it (HAND). State the multi-target count before and after.
- **I3:** the old-spelling census for 0x008DB030 / 0x00991C10, which decides rewitness (HAND) or delete for each old line.

## Item 2: port_onto_header as a recipe (NF524 ported 14 of 18; that is the calibration)
1. **Screen first, with no compile.** HP28's SLOT_PDB_CLASSES.tsv, kind port_onto_header, has 532 pairs
   (`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_hp28_handback/`). Screen out:
   - binders in T3 columns 2 / 3;
   - stale selves (the row's HEAD source no longer has the spelling);
   - headers that do not declare the member with the PDB signature: those go to the header lane, so list them.

   Write PORT_SCREEN.tsv with counts.
2. **Then batches of up to 50 rows, grouped by header, probing first** (one compile, then pk's `# leaf`; NF524 found this decisive).
   Stop when a batch yields fewer than 15 ported rows.
3. **The first batch also takes:**
   - NF523's 8 slot-spelling-wrong `??_E` rows: 0x0052E2F0, 0x0053FC30, 0x0055C8D0, 0x00739EE0, 0x0079BDF0, 0x007A50F0, 0x009EA230,
     0x00ABECF0;
   - 0x0069B790 and 0x008571A0, which need engine/CIntelligentPointer.h. HP29 did not edit that header, so it is free.

## Item 3: the three namespace rows (R524-3)
0x0056E3E0, 0x0069DF50 (NCameraModes) and 0x007650D0 (NShape). NF524's probes are in its `held_probes/`. **R524-3:** replace the
base's `v00` with a virtual dtor in the same unit, in NF522's 0x00BDE860 form: no new vfptr, the same size and offsets. That form is
allowed only when:
- PDB or RTTI evidence shows the base's slot 0 is a virtual destructor;
- the slot reader on the new object reads slot 0 as the namespaced `??_E`;
- no other table line of the row reads NOT_REPRODUCED.

If the base has an engine header, port onto it instead.

## Rulings in force
- **R524-1:** decided by pk's reach column, not objgate. A gained pick-any copy that reads `leafref n, reach n` may land, NOADDR
  included. A gained `reach y` copy must read EQ (give pk its address with `--addrs`) or the row is held. `__fltused` needs no line.
- R522-6 / R522-8, the old-spelling census: a spelling another landed object still emits is rewitnessed in HAND, never deleted.
- Hand-back shape: paired rows share one unit value; RESULTS.tsv has one header; any line witnessed outside the run goes in HAND.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF525/`. Lock owner `NF525`.
  Lock only the rows you edit, and list them in LOCKS.txt.
- Tools: NF524's `tools/`. The slot reader is
  `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py` (set `RV_A` to a work dir in your
  folder).
- **Stay off:**
  - NF524's I1 rows (in its batches/I1/rows.txt; the coordinator is landing them);
  - 0x0052EEC0 (held);
  - 0x00548790 (its 14 accessors are a header-lane item).
- **The other agent is HP30** (header lane). Stay off 0x0043B570 (read-only for you), the stat-bar binders 0x00443190 / 0x004431F0 /
  0x00443220 / 0x00443C50 / 0x00443CA0, 0x00436560 and the *Def headers HP30 is editing. If a row's header is one HP30 is editing, write
  it down and move on.
- Write only in your own folder. That includes redirects: never /tmp or elsewhere.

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
