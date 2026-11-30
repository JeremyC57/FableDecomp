# NF521 (2026-11-30): recipe round 1, the T1 binder respells (one recipe, 50-row batches, until it stops producing)

This is the first **recipe round**: one mechanical recipe applied in batches, instead of a few hand-picked items.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. Look up a
cited ruling in BRIEF_NF_BATCH.md only when a case needs it. CLAUDE.md's naming and byte-purity rules apply.

## The recipe
**The pool** is `/home/user/FableDecomp/rebuild/candidates/manual/naming/recipes/T1_BINDER_RESPELL.tsv`: 1,923 lines, 1,361 targets,
1,553 distinct binder rows, ordered fewest binders first. It is read only for you: copy it into your folder, and hand back your updated
copy as the status file.
- Each line is a target whose own landed self is already the PDB name (`target_self_pdb`), and one landed **binder** row that reaches
  that address under another spelling (`binder_spelling`).
- The GetSubDef family is excluded.

**The edit:** in the binder row's source, respell its reference (the extern / member declaration it calls or reads) to the target's
PDB self. The binder's own self and body do not change.
- Expected object change: undefined symbols only. That is the **rename-only** case: HEAD and new objects are equal under a map that
  touches undefined symbols alone.
- If the respell needs more than a renamed declaration, the line is not rename-only. Write it into the status file with the reason, and
  move on. Cases that need more:
  - the class must change;
  - a header must be included that the row lacks;
  - the signature changes the code.

**Guards (a line that fails one is not respelled; write the reason in the status file):**
- **Folded address:** the binder's spelling is itself a name in a PDB set, of another class or function. That is identical-COMDAT
  folding, and the binder may be right.
  - Check it with `grep -F` in `ghidra_out/egor_pdb_names.tsv`, `ghidra_out/fablewin_pdb_names.tsv` and
    `ghidra_out/egod_carved_names.tsv`.
  - Status `folded`, with both names.
- **Shared header:** when the binder models the target's class locally and an engine header exists for it, the respell may need the
  header. Do it on the header only if the row already includes it. Otherwise status `needs_port`.
- **The target's self must still be the PDB name** in a fresh tracker rec dump. HEAD moves, so check each batch.
- Lines whose binder is locked, claimed or named in T3 columns 2 / 3: status `held`, with the reason.

**Gates:**
- **Calibration:** run the digest's full gates on the first ten respelled binder rows: vland, leaf raw-equal, pk_all `--leaf`,
  name_gate, the definer link with a planted control, callee pairs, the table re-derive, and the tracker. If the full gates find
  anything the reduced set would miss, stop and report it in RULINGS_NEEDED.tsv.
- **After calibration, the reduced gates per row:**
  - vland HEAD = new;
  - the objects equal under the undefined-symbol rename map (write the map);
  - the table re-derive: each binder's old-spelling line becomes a replace;
  - per batch, a tracker dry run with the expected moves stated first, and 0 new splits.
- A target moves to agree_pdb only when all its binders are respelled. State that per target.

**Batches:** at most 50 binder rows per batch, in file order, as land_scripted run dirs (`batches/R1`, `R2`, ...). Each binder is one
UNITS.tsv row with kind `-`, and its own address as its unit.

**Stop:**
- **Yield stop:** stop when a batch of 50 lines yields fewer than 15 respells.
- **Context stop:** hand back when context gets short.
- Hand back the gated batches plus the status file, with every line you touched marked: `respelled` / `folded` / `needs_port` /
  `held` / `not_rename_only`, with the reason.

## Also: one count (no compile)
Count the landed rows that bind a `?Xfer_*@CPersistContext` stand-in (NF520's F520-2). Give the number of rows and of distinct
stand-ins, and say whether one recipe would cover them. Write it in NOTES.md.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521/`. Lock owner `NF521`;
  lock only the binder rows you edit, and list them in LOCKS.txt.
- **Tools:** copy what you need from NF506's hand-back (`rebuild/candidates/manual/pending/2026-11-29_nf506_handback/tools/`: its binder
  respell, census and objeq scripts) and NF520's (`/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520/tools/`:
  objeq520.py). Fix their hard-coded paths.
- **The slot reader** is `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r28/nf501/rv/tools/witness501s.py`
  (read only; copy it). It is only needed when a binder emits a `??_7`.
- **The other agent is HP27** (header lane). Stay off its rows:
  - 0x0043B570;
  - the Damage / HTC drawers (0x00442D50, 0x00442E60, 0x00443840, 0x00443930, 0x004446E0, 0x004448A0, 0x0064D3DA, 0x006542A4,
    0x0043FCF0);
  - the stat-bar DeleteData rows (0x00444D90, 0x00444DD0, 0x00444E10, 0x00444E50).

  Mark any pool line that touches them as `held`.
