# P4B_DN1: the insufficient-evidence note on descriptive lines (PLAN4 B8, ruling R6)

This is a docs kit, table-only, with no build. It holds the script, its outputs, the exception list and a held list.

**Revision 2 (supersedes e6f54db649; do not apply the first version).** The first version would have appended "no PDB / RTTI name found" to 87 lines whose own basis cites a PDB source (e.g. `best-evidence:pdb-name-wchar-mangling`, a PDB name re-mangled for VC7.1's wchar_t; `one-source:egor-pdb-initializer`, a PDB initializer name with a per-TU `?A0x` hash). Those lines are now held, neither annotated nor listed for retirement, pending one question to the coordinator. Gate step 3 only adds DESCRIPTIVE lines, so the coordinator applies the table edit in an idle gap by rerunning the script.

The changed `descriptive_names.tsv` is not committed here: it is 801 KB, over the 400 KB file limit, and a diff of it is about as large. Instead, `SUMMARY.txt` gives the input and output sha1 so the result can be checked.

## What the script does (`dn1_note.py`)
It appends `no PDB / RTTI name found; insufficient naming evidence` to each line of `rebuild/oracles/descriptive_names.tsv` that lacks that wording.
- **Where:** after the basis, as ruling R6 asks. The note goes at the end of column 4 (the note), joined by `; `. Column 3 (the basis) is never changed. Its tokens (`one-source:<which>`, `style`, ...) are what `descriptive_check.py` reads.
- **Which lines:** a line is annotated only when all four hold:
  1. its symbol is in no PDB name set (Ego_r `egor_pdb_names.tsv`, FableWin `fablewin_pdb_names.tsv`, Ego_d `egod_carved_names.tsv`). The script reads these through `naming_status.pdb_sets()`, so the tracker's own reading applies, including the `??_E` / `??_G` alias;
  2. its address has no RTTI label (`labels_rtti_port.tsv`, `labels_rtti_port_dtors.tsv`, which is the tracker's `rtti` field);
  3. its address is not `agree_proc` in a tracker dump (`--rec`);
  4. its address is not on the R10 proven list (`--proven R10_PROVEN.tsv`).
- **Exceptions:** every other line that lacks the note goes to `EXCEPTIONS.tsv` with its reason. These lines are due for retirement by the kit that lands their proof; they are not annotated.
- **Held (`HELD.tsv`):** the symbol is in no name set, but the basis (column 3) cites a PDB source (regex `pdb|egor|egod|fablewin|anniversary`). The note would be false there, and the name is not proven at the address either. These 87 lines wait for a ruling.

## Result at d36c6b426d (dump-rec of the same tip)
| | lines |
|---|---:|
| already carrying "insufficient naming evidence" | 11 |
| annotated (`ANNOTATE.tsv`) | 2,269 |
| exceptions (`EXCEPTIONS.tsv`) | 212 |
| held, the basis cites a PDB (`HELD.tsv`) | 87 |
| total | 2,579 |

Exceptions by reason:
- **206, `pdb_name`:** the symbol is now in a PDB name set. 186 are FableWin only, 16 Ego_r + FableWin, 3 Ego_d, 1 Ego_d + FableWin. By basis: 193 `one-source:*`, 11 `two-source:*`, 1 `best-guess`, 1 `best-evidence`. In the tracker, 205 are agree_descriptive and 1 is split_pdb_multi. Each one is a retirement candidate under the one-PDB rule (owner 2026-11-30). Ruling R11 still applies, though: a name both PDBs hold proves the spelling, not the address. So a line whose placement is one-source keeps its descriptive line until a Tier A / B placement check passes. The list names them; it does not retire them.
- **6, `r10_proven`:** the anonymous-namespace `REACTION_MANAGER_DEF_INSTANTIATION_NAME` datums (0x013B86F4, 0x013B8798, 0x013B89D4, 0x013BAB80, 0x013BAE6C, 0x013BC3A0). They are proven by R10 order with their own name withheld, not unique, and have no agree_proc line yet. They retire in the commit that lands their mechanism (R10 (4)).
- **0, `agree_proc` / `rtti_label`:** the 17 agree_proc datums of P4B_EP7 already had their lines retired there, and no RTTI-labelled address remains on the registry.

Held by basis: 44 `best-evidence:pdb-name-wchar-mangling`, 25 `one-source:egor-pdb-initializer`, 8 `one-source:pdb`, 3 `two-source:pdb-and-retail-caller`, 2 `one-source:codex-p30-pdb-ldata-claim`, 1 each of `pdb-local:wordwrap.obj`, `one-source:egor-pdb-fields`, `one-source:egod`, `best-evidence:pdb-static-name` and the Anniversary-PDB line. The annotated buckets were read: `style` 1,385 (plus 23 `style:*`), `one-source:gamecoda-sdk` 410, `one-source:caller-binding` 271, `TLC` 59, `slot-position` 47 (GameCODA SDK vftable slots, not RTTI), SDK / caller / libpk / vendor sources. None cites a PDB or RTTI name; one note (0x00992220) mentions both PDBs only to say the instance is in neither.

Of the 2,269 annotated lines, 437 already carried looser wording ("no PDB name", "insufficient evidence", ...). PLAN4 G1's grep counted these among its 449. They get the canonical short note too, so one exact grep finds every best-guess line. To skip them, add their addresses to an exclude list before `--write`; the script needs no change for that.

## Checks made (lane: `p4b/dn1/`)
- Every changed line is the old line plus the suffix (2,269 lines). Line count, column count (4), LF line endings and ASCII encoding are unchanged.
- **Idempotent:** after the run, the lines lacking the note are exactly the 212 exceptions plus the 87 held lines, so a second run changes nothing.
- `descriptive_check.py`, run on a clean tip (e6f54db649), prints the same 547 lines on the input and on the output (546 FAIL, all present before; it reads columns 1 to 3 only).
- **The tracker cannot move:** `naming_status.py` reads only columns 1 and 2 of the registry (lines 506 and 636), so the dump is unchanged by construction.

## Applying (coordinator, idle gap)
Rerun the script on the tip, since the registry changes as kits land, instead of copying a stale file:
```
python3 tools/decomp_pipeline/naming_status.py --out $OUT/trk --dump-rec $OUT/rec.json
python3 rebuild/candidates/manual/pending/2026-12-15_plan3/P4B_DN1/dn1_note.py --rec $OUT/rec.json \
    --proven rebuild/candidates/manual/pending/2026-12-15_plan3/P4B_DN1/R10_PROVEN.tsv --out-dir $OUT/dn1 --write
```
Then commit `rebuild/oracles/descriptive_names.tsv`. Suggested subject: `docs: descriptive_names.tsv lines without a PDB or RTTI source carry the insufficient-evidence note (P4B_DN1, ruling R6)`.

The run prints the counts and both sha1s. At d36c6b426d the input sha1 is 62b520495b and the output sha1 7d42a8a998.

## Tracker moves
0, by construction. Passed / failed / unopened: 2,269 lines annotated, 212 listed as exceptions, 87 held, 0 failed.
