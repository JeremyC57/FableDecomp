# NF506 (2026-11-29): scale the virtual-letter respells, the tp datum binders, F2 as Option S, the witness-pass follow-ups (no header changes)

NF505's letter pilot landed 46 of 50 (92%) with its generator fixes, so the route scales. Its hand-back is in
`rebuild/candidates/manual/pending/2026-11-29_nf505_handback/`. The coordinator is landing its batches S1, V1, V2, HS, B2, T3 and E1
while you start: do not touch those rows, and check every row you edit against HEAD first.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R505 and RHP10).
- **NF505's hand-back:** LETTERS.md, THUNKS.md, NOTES.md, FOLLOWUPS.tsv, RULINGS_NEEDED.tsv, tools/ (access505 with `--slot-own
  --virt-inherit --multi-scope`, embren505, gate505, namegate505, censusv505, ref_scan505, layout505, deflink505, datum505.py,
  einitev505.py), tracker/, evidence/ (TP_DATUM_BINDERS.tsv), batches/ (the run-dir form to copy). Copy the tools into your folder and
  fix their hard-coded `agentNF505` paths first.
- **The witness pass:** `rebuild/candidates/manual/batches/2026-11-29_landing_wpass_tables/` (README.md, MULTI_TARGET.tsv, HELD_LINES.tsv).
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF506/`, lock owner `NF506`.
**The other agent is HP11** (header lane, lock owner HP11). The coordinator locks rows as COORD while it lands; a COORD lock is "come
back later", not a hold. Lock only rows you edit; a compile-only census, link set or pk read takes no lock. Build your own caches and
recompute before each batch: HEAD moves under you.

## Work, in order
1. **Scale the virtual letters.** NF505's 94 prescreened rows outside its pilot (LETTERS.md; census cached), in 50-row batches, with
   NF505's generator and gates and no hand edits. Re-screen each batch against HEAD first. Stop when a batch lands under 60%, and write
   each failing sub-shape with a route. Then generate the rest of the 180 that NF505's funnel dropped, if a generator gap (F505-5) can be
   closed by a tool change without hand edits; destructors (`??1`, 19 rows) are their own sub-shape.
2. **The tp datum binders (F505-1, F505-2).** 0x00436FB0 first: it is the only blocker of 0x013BA854, and it has B2's form (datum505.py's
   `Instance` -> private static `PClass` edit) as a one-row unit. Then the other tp datums' stand-in binders by datum, smallest first;
   0x013B8790 (CPlayerGui, 19 binders) last. The new spelling's census is unscoped (R505-1).
3. **F2 under R505-4.** 0x00B7EEC0 and 0x00B7F3B0 each become an Option S thin row on its FORCEINLINE definer (0x00B761D0 / 0x00B751F0):
   the thin row grades its own Leaf under strict leaf, s_unit_check passes, and the definer link shows 0 duplicates.
4. **Witness-pass follow-ups.**
   - 0x00C89BE0: its self is the made-up `_FtoL@8`; its caller binds `_vorbis_ftoi@8` (a second file-static copy of libvorbis os.h's
     helper). Respell the self if the gates pass; it is a static, so check the object's symbol storage class and the R499-3b name gate.
   - MULTI_TARGET.tsv: each `witness_mislabels` / `witness_borrows_name` line is a landed witness row binding another class's name.
     Respell the witness's spelling to the target's real name (RTTI class or the target's self), smallest unit first, as binder units.
     A `no_rtti_at_target` line is research only: say what the target is.
   - F505-7: the 3 HEAD bindings with no table line (0x00730070, 0x007F7870) as R495-2 table repairs (an `add` line re-derived with
     reloc_identity).
5. **If there is time:** F505-3 (the 3 layout holds: drop the +0 stand-in, R488-2 / R484-4) and F505-4 (0x00852160's caller: read
   whether its call is qualified).

## Gates (each row)
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal (a thunk or Option S unit: R503-1 / R500-3).
- r449d strict HEAD v new not worse; a strict-debt row whose pk NEQ copy is leaf-referenced is a hold (R502-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- pk; `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD; state the planted copy's expected count before the run (R504-8).
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. The coordinator's witness pass just added 139 lines: re-derive against the current table.
- A compiled census of every row naming a respelled member or datum (old spelling may be scoped by type, R504-5; the new one is not).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every
  row that should close and does not, write why.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis.
- Every T3 line naming a target, matched by tag and address (R499-8); pull and restore per R505-1.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json` and `orig/`, and a `// Leaf:` line on every self row.
- `tools/`, `tracker/`, `LETTERS.md`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md, RULINGS_NEEDED.tsv,
  FOLLOWUPS.tsv, LOCKS.txt.
- At most 50 rows per batch. No retail or donor byte dumps in any file.
- Hand back after items 1-3, when the rest needs rulings, or when context is getting short. Release your locks in the hand-back.

Rules:
- One heavy compile job at a time. Each compile batch is its own call.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form**, and never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection `> /dev/null` is fine). Use
  naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1 before importing a repo module) or in `/tmp` outside your folder;
  never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. Create an `evidence/` folder first.
