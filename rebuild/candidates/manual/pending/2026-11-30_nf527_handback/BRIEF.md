# NF527 (2026-11-30): the port_onto_header candidates from NF525's screen, in batches by header

The second naming agent, alongside **NF526** (HP30's header_lane screen pairs, the stat-bar binders 0x004431C0 / 0x00443BD0 /
0x00443C10, and 0x00454F7C). Your rows are disjoint from NF526's rows. If a row turns out to be in both sets, NF526 keeps it.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD is f8b6cb5178.** Never run git, even read-only. The coordinator is landing NF525's hand-back: I2 (0x00647AB4, 0x0055BAE0,
0x0055BBF0, 0x0055BDE0, 0x0043CB60), I3 (0x008DB030, 0x00991C10) and P1 (0x00405A10, 0x004CBE00, 0x00403F90, 0x006C5080). You will
get a "HEAD moved" message. Those 11 rows are not yours.

**Input:** NF525's screen, `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF525/`.
- `PORT_SCREEN.tsv` (verdict column `verdict`) and `PORT_SCREEN_COUNTS.txt`. There are 322 `candidate` pairs: 317 whose catalog class
  is the slot class, and 5 that differ.
- `work/cand_rank.tsv` ranks them by retail length, smallest first.
- NF525's NOTES.md, its `tools/`, and batches/P1, the calibration: 4 probed, 4 ported, in the landed explicit-instantiation form.
  Copy anything you need into your own folder. Do not edit NF525's folder.

## Item 1: the port_onto_header candidates, by header
1. Re-check each pair against HEAD before you lock it: the row's source still has the old self, and no T3 line names it (R499-8).
2. Group the rows by header. **Probe one row per header first**: one compile, then pk's `# leaf`. Then batch the group.
3. Batches of 30 to 50 rows. **Stop rule:** stop the recipe when a full batch yields fewer than 15 ported rows, and write the reasons
   in NOTES.md.
4. The 5 class-mismatch candidates (`catalog_class_v_slot_class` = differs): **read each by hand. Do not batch them.** Land one only
   when the slot class is the row's own class by PDB or RTTI evidence. Otherwise list it in FOLLOWUPS.
5. **The 64 `inherited_slot` pairs stand screened out (R525-3)**, with one exception: if a PDB set names the slot symbol at that exact
   target, the pair is a candidate. Check that with an exact grep of the three PDB name sets, and list the pairs you add back.
   - For the rest, write `INHERITED_ROUTING.tsv`: each target, the derived class and its override's PDB name, and whether the derived
     header declares that override.
     - If it does, the route is `naming`; batch those rows after the candidates if there is time.
     - If it does not, the route is `header_queue`, and the coordinator queues it.

## Item 2: after the "HEAD moved" message for NF525
- **0x004B6AA0 and 0x009A6B70:** the CQuestManager / CDriveManager twins of 0x0043CB60. Port them onto
  `engine/CTBaseSingletonNoDefaultAlloc.h` the way NF525's I2 ports 0x0043CB60, with `FABLE_RETAIL_SINGLETON_INLINE_DTOR`, in
  NF525's batches/I2 recipe.
  - This answers R525-2: their `??_7` leaf pairs to 01239370 / 0129AFEC become template spellings. Do not add the stand-in pairs.
- **0x0043B570 (R525-1):** define `FABLE_RETAIL_SINGLETON_INLINE_DTOR` in the CPlayerGui ctor row, so that its pick-any
  `??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` copy reads EQ at 0x0043CB60 (now 30 v 31 bytes).
  - Probe with VC7.1 first (RHP30-3).
  - The leaf must stay raw-equal, and pk_all `--leaf` must show no other copy getting worse.
  - It is a 3,661-byte row with 82 table lines, so run the full re-witness with the control.

## Item 3: the rows NF525 did not reach
- NF523's 8 slot-spelling-wrong `??_E` rows: 0x0052E2F0, 0x0053FC30, 0x0055C8D0, 0x00739EE0, 0x0079BDF0, 0x007A50F0, 0x009EA230,
  0x00ABECF0. Each is a destructor / class unit (R507-2).
- 0x0069B790 and 0x008571A0, on `engine/CIntelligentPointer.h`.
- **The namespace rows 0x0056E3E0, 0x0069DF50 and 0x007650D0 (R524-3, F525-4).** First check whether each row's base is the class in
  `engine/NCameraModes_CBase.h` or an `engine/NShape*.h`. If it is, port onto that header. Only otherwise use NF522's 0x00BDE860 form,
  under R524-3's three conditions. NF524's probes are in its `held_probes/`, and NF525's are in `held_probes_nf524/`.

## Not yours
- NF526's rows: HP30's HEADER_LANE_SCREEN pairs (`.../r29/HEADER_LANE_SCREEN_hp30.tsv`, verdicts yes / opt-in), 0x004431C0,
  0x00443BD0, 0x00443C10 and 0x00454F7C. Check NF526's `LOCKS.txt` before you lock anything.
- NF525's 11 landing rows (above).
- **Stay off:** 0x0052EEC0 (held), 0x00548790 (header queue), and any target in HEADER_QUEUE.tsv.
- Never edit rebuild/include. A row that needs a header change goes to FOLLOWUPS with the change it needs.

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a pick-any copy in another row, which your run does not edit, is debt, not a hold.
- **R525-2:** never make a symbol two-target. The multi-target count must stay 21 -> 21.
- **R522-6 / R522-8, the old-spelling census:** an old spelling that another landed object still emits is rewitnessed in HAND, never
  deleted.
- **Hand-back shape:** a row and its callee rows share one unit value (check each new object's UND set against the other rows' new
  selves). RESULTS.tsv has one header line. Lines witnessed outside the run go in HAND. Write EXPECTED_MOVES.tsv (address, from, to)
  from your tracker run.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF527/`. Lock owner `NF527`.
  Lock only the rows you edit, and list them in LOCKS.txt.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder, including redirects.
- Another agent (NF526) is compiling on this machine: one heavy job at a time.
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
